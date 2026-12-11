#!/usr/bin/env bash
source "$(dirname "${BASH_SOURCE[0]}")/benchmark_common.sh"

# Width, height, entities, ticks
run_benchmark world_size <<'CASES'
20  20  100   0
20  20  100 100
40  40  100   0
40  40  100 100
80  80  100   0
80  80  100 100
160 160 100   0
160 160 100 100
CASES
