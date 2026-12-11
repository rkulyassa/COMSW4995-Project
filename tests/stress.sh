#!/usr/bin/env bash
source "$(dirname "${BASH_SOURCE[0]}")/benchmark_common.sh"

# Width, height, entities, ticks
run_benchmark stress <<'CASES'
2000 2000   100      0
2000 2000   100   1000
  20   20   100  10000
  20   20   100 100000
  50   50  2500      0
  50   50  2500   1000
 100  100  2500      0
 100  100  2500   1000
 100  100 10000      0
 100  100 10000    100
CASES
