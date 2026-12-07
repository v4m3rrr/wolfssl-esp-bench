#!/usr/bin/env bash

set -u

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

input_dir="$script_dir/benchmarks"
results_dir="$script_dir/results"
mkdir -p $results_dir

for file in "$input_dir"/*-{sign,verify}.csv; do
    [[ -f "$file" ]] || continue
    [[ "$file" == *MEASURE_MEMORY* ]] || continue

    mem="$file"
    input="${file/-MEASURE_MEMORY/}"

    output="$results_dir/$(basename $input)"
    "$script_dir/scripts/merge.py" "$input" "$mem" "$output"
done
