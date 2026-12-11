#!/usr/bin/env bash
source "$(dirname "${BASH_SOURCE[0]}")/benchmark_common.sh"

# Width, height, entities, ticks
run_benchmark ticks <<'CASES'
20 20 100    0
20 20 100   10
20 20 100  100
20 20 100  500
20 20 100 1000
CASES
