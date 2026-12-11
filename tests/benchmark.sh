#!/usr/bin/env bash

test_dir=$(dirname "${BASH_SOURCE[0]}")
for test in world_size world_shape entities ticks dense_world; do
    bash "$test_dir/$test.sh"
done
