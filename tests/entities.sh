#!/usr/bin/env bash
source "$(dirname "${BASH_SOURCE[0]}")/benchmark_common.sh"

# Width, height, entities, ticks
run_benchmark entities <<'CASES'
20 20   0   0
20 20   0 100
20 20  25   0
20 20  25 100
20 20  50   0
20 20  50 100
20 20 100   0
20 20 100 100
20 20 200   0
20 20 200 100
20 20 300   0
20 20 300 100
20 20 399   0
20 20 399 100
20 20 400   0
20 20 400 100
CASES
