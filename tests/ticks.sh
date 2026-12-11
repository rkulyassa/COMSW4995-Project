#!/usr/bin/env bash
source "$(dirname "${BASH_SOURCE[0]}")/benchmark_common.sh"

# Width, height, entities, ticks
run_benchmark ticks <<'CASES'
20 20 100     0
20 20 100     1
20 20 100     5
20 20 100    10
20 20 100    25
20 20 100    50
20 20 100   100
20 20 100   200
20 20 100   250
20 20 100   500
20 20 100   750
20 20 100  1000
20 20 100  2000
20 20 100  5000
20 20 100 10000
20 20 100 15000
20 20 100 20000
20 20 100 25000
CASES
