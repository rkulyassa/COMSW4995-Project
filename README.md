# C++ Design Final Project - Ecosystem simulator

This project runs a deterministic simulation with predator-prey entities in a model ecosystem.

## Quickstart / general usage

From the project root:

```sh
make
```

then, run the simulation, passing the necessary args (example values used here):

```sh
make run TRACE_FILE=sim.trace ENTITY_COUNT=12 WIDTH=8 HEIGHT=6 NUM_TICKS=20 TRACING=on SEED=42
```

or, call the binary directly:

```sh
./sim first.trace 12 8 6 20 on 42
```

The total elapsed time (in milliseconds) of the simulation is written to stdout.

## Command reference

```text
./sim trace_path entity_count width height num_ticks on|off [seed]
```

```text
make run TRACE_FILE=trace_path ENTITY_COUNT=entity_count WIDTH=width HEIGHT=height NUM_TICKS=num_ticks TRACING=on|off [SEED=seed]
```

| Argument | Meaning |
| --- | --- |
| `trace_path` | Output file path. |
| `entity_count` | Initial number of entities. |
| `width`, `height` | Grid dimensions in cells (both need to be >0). |
| `num_ticks` | Number of steps/ticks to iterate the simulation for. |
| `on\|off` | Toggle whether the trace file is written to or not. |
| `seed` | **Optional**, integer >0. If not provided, simulator will use `std::random_device` |

The JSON trace file that is outputted includes:
- board dimensions
- species/entity type and ID
- entity positions per tick

## Visualize a trace

Run the simulation with tracing enabled, then open [viewer.html](viewer.html) in your browser. Select the generated `.trace` file under **Trace file**, then click **Play** or use the slider to jump to a specific tick.

## Latency benchmarks/tests

- Run `./tests/benchmark.sh` for the suite, or an individual test, for example `./tests/world_size.sh`.
- `tests/stress.sh` can take awhile, so it's ran separately.
- Each script rebuilds `sim` and runs with tracing disabled.
- Each trial is repeated 5 times (to reduce noise) and on 3 different seeds.
- Tests can be easily extended by adding new rows in the scripts.

Each test writes `trials.csv` in a new directory in `benchmark-results/`, and records the relevant metrics for every run.
