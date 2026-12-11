#!/usr/bin/env bash
source "$(dirname "${BASH_SOURCE[0]}")/benchmark_common.sh"

# Width, height, entities, ticks
run_benchmark world_shape <<'CASES'
10 40 100   0
10 40 100 100
20 20 100   0
20 20 100 100
40 10 100   0
40 10 100 100
CASES
