# Ecosystem simulator - Tutorial

This tutorial walks through how to run a small simulation, and demonstrate how the ecosystem works in general.

## 1. Build and run

From the project root:

```sh
make
./sim sim.trace 12 8 6 20 on 42
```

This places 12 entities on an 8 × 6 board and runs 20 ticks. The terminal prints the elapsed time in milliseconds. The simulator writes the replay to `sim.trace`, replacing any existing file with that name. Seed `42` lets you repeat the run on the same build.

## 2. Watch one tick

Open viewer.html locally in your browser (you can drag it in) and select `sim.trace` under **Trace file**. Tick 0 shows the starting board. Click **Next** to advance one tick and **Previous** to compare the two states.

Plants stay put. Herbivores eat plants and carnivores eat herbivores. Click **Play** to watch the rest of the run, or drag the slider to revisit a tick. There are 21 frames including the starting board.

## 3. Explain a disappearance

Open `sim.trace` in a text editor and find a frame with a nonempty `consumptions` list. On our build, tick 1 contained this event.

```json
{"consumer": 5, "prey": 3, "mover": 5, "x": 6, "y": 4}
```

Look up IDs 5 and 3 in the `species` map at the top of the file. Herbivore 5 moved into cell (6, 4) and ate plant 3. In the new frame, ID 5 occupies that cell and ID 3 is gone. Your IDs may differ across builds.

## 4. Time the same run

```sh
./sim sim.trace 12 8 6 20 off 42
```

Changing only `on` to `off` repeats the simulation without writing a trace. The original replay stays intact. For more timing experiments, see `Manual.md`.
