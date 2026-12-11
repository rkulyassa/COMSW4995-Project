#!/usr/bin/env bash
source "$(dirname "${BASH_SOURCE[0]}")/benchmark_common.sh"

# Width, height, entities, ticks
run_benchmark world_shape <<'CASES'
  1 100 100   0
  1 100 100 100
  2  50 100   0
  2  50 100 100
  4  25 100   0
  4  25 100 100
  5  20 100   0
  5  20 100 100
 10  10 100   0
 10  10 100 100
 20   5 100   0
 20   5 100 100
 25   4 100   0
 25   4 100 100
 50   2 100   0
 50   2 100 100
100   1 100   0
100   1 100 100
CASES
