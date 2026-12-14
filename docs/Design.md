# Ecosystem simulator — Design document

We built a small predator–prey simulation to study how C++ design choices affect runtime. We wanted to replay a run to check the rules, then time the same workload with file output disabled. A grid gives us a simple way to vary both population and density while keeping the rules fixed.

## Who owns the state?

`RandomEntityGen` picks a species and a starting cell for each entity. It marks occupied cells in a temporary `std::vector<bool>` and retries duplicate draws. This is simple for sparse boards, but finding the last few free cells can take many retries on a nearly full board.

`main` moves the resulting `std::vector<std::unique_ptr<Entity>>` into `World`, then moves the world into `Simulation`. Each entity has one owner. The pointers let us store different derived types together, and a virtual destructor makes it safe to destroy them through the base class. The cost is a separate allocation per entity and an extra pointer to follow during a search.

`Entity` holds an ID and a position. Two virtual functions separate species behavior from the rules of the board. `moves()` lets plants opt out of movement, and `can_eat()` lets each animal recognize its prey using `dynamic_cast`. This keeps the movement loop independent of species names. Adding a species still requires updating the generator, trace labels, viewer, and any predators that can eat it.

## What happens during a tick?

`World` sorts entities by ID with `std::ranges::sort` and checks for duplicate IDs, overlapping positions, and out-of-bounds starts. It then uses that order for every tick. Each animal picks uniformly from its in-bounds neighbors above, below, left, or right. If there are none, it stays put.

The world scans the entities vector for the target cell's occupant. If none is found, then that means the cell is empty and so the entity can move. Otherwise, the world checks whether the mover can eat the occupant, then whether the occupant can eat the mover. If neither can eat the other, the move is blocked.

For example, suppose herbivore 2 moves into carnivore 7's cell. The carnivore eats the herbivore immediately. When ID 7's turn comes, it can still move. If the carnivore had moved first and eaten a higher-ID herbivore, that herbivore would lose its turn. Updating in place makes these encounters easy to resolve, but ID order affects the outcome.

We call `reset()` on the prey's pointer immediately when it get's eaten. Later searches and turns skip these empty slots. Finally, at the end of each tick, `std::erase` removes the null pointers, thus decreasing the size of the entities array over time.

## Replaying a run

An explicit seed controls placement, species selection, and movement. Together with fixed turn order, this makes runs repeatable on the same build. Random engine and distribution implementations can vary across standard libraries, so it's helpful to save the trace when we want to share an exact replay.

`Simulation` writes to the local trace file - the initial state at tick 0 and a snapshot after each step when given a `Trace` pointer. The trace stores species once per ID and records each encounter's mover, consumer, prey, and location. In the example above, the final positions alone could hide the collision if the carnivore moved away. Recording the event preserves what happened. With tracing off, the simulation skips event collection and frame output.

## Measuring the cost of a tick

With N live entities, each of up to N movers may scan all N slots. That gives a worst-case cost of O(N^2) per tick.

For a test, we varied the starting population on an 80 × 80 board using `tests/entities.sh`. Each entry below is the median elapsed time across 15 trials with tracing off, five each for seeds 123, 456, and 2026. The zero-tick runs measure setup and cleanup.

| Starting entities | 0 ticks (ms) | 100 ticks (ms) |
| ---: | ---: | ---: |
| 100 | 0.016 | 0.474 |
| 500 | 0.057 | 6.110 |
| 1,000 | 0.105 | 17.386 |
| 2,000 | 0.210 | 56.998 |

From our testig, doubling the starting population from 1000 to 2000 roughly doubled setup time and more than tripled total time for 100 ticks. The live population shrinks as animals eat, so these timings combine search cost with changes in the number of movers.