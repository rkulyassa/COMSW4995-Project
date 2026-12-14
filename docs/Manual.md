# Ecosystem simulator - User manual

## Build and run

- Requires C++20 compiler.
- Run `make` from the project root to build `sim`.
- Use `make clean` to remove the executable.
- Then, to run a simulation:

```text
./sim trace_path entity_count width height num_ticks on|off [seed]
```

| Argument | Accepted values and behavior |
| --- | --- |
| `trace_path` | Nonempty path, required even with tracing off. |
| `entity_count` | Starting population from 0 through `width * height`. Species are chosen randomly. |
| `width`, `height` | Positive integers in cells. Their product must fit in a signed `int`. |
| `num_ticks` | Integer from 0 through `INT_MAX - 1`. Zero gives just the starting state. |
| `on` or `off` | `on` creates or overwrites the trace file. `off` leaves the path untouched. |
| `seed` | Optional nonnegative integer, including 0. Omit to use `std::random_device`. |

Numeric arguments must fit in a signed `int`. Use the same seed, inputs, and build to repeat a run. The trace does not store the seed.

You can also build and run in one command. Only `SEED` is optional.

```sh
make run TRACE_FILE=sim.trace ENTITY_COUNT=12 WIDTH=8 HEIGHT=6 NUM_TICKS=20 TRACING=on SEED=42
```

## Output and playback

On success, `sim` prints elapsed milliseconds to standard output, (this includes the time it takes to setup, run the simulation, cleanup, and any trace writing)

Open viewer.html locally (you can drag it into your browser) and select the JSON trace under **Trace file**. Use **Play**, **Previous**, **Next**, the frame slider, and **Speed (ticks/s)** to control playback.

| JSON field | Contents |
| --- | --- |
| `width`, `height` | Board dimensions |
| `species` | Maps each initial ID to `plant`, `herbivore`, or `carnivore`. |
| `frames` | One snapshot for each `tick` from 0 through `num_ticks`, inclusive. |
| `entities` in each frame | Surviving entities with `id`, `x`, and `y`. |
| `consumptions` in each frame | Each encounter where something was eaten, with `consumer`, `prey`, `mover` IDs and cell `x`, `y`. |

## Rules and limits

Animals act in ascending ID order. Each attempts one random horizontal or vertical step within the board. Plants stay still. Carnivores eat herbivores and herbivores eat plants. Other occupants block movement.

Large populations slow down cell searches. Long runs can produce large traces because every frame lists all survivors. Set tracing to `off` for measuring simulation latency.

## Benchmarks

Run `./tests/benchmark.sh` for the standard suite or a specific test like `./tests/entities.sh`. Run the longer `./tests/stress.sh` separately. Each test writes a new `trials.csv` under `benchmark-results/` with inputs and elapsed milliseconds for five repeats per seed across three seeds.
