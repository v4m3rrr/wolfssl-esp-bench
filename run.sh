#!/usr/bin/env bash

set -u

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if [[ "$#" -lt "1" ]]; then
        echo "Usage: $0 <target> [tunes...]" >&2
        exit 1
fi

target="$1"
shift 1 
tunes=("$@")

if ((${#tunes[@]})); then
    mapfile -t tunes < <(printf '%s\n' "${tunes[@]}" | sort -r)
fi

port="/dev/ttyUSB0"
file="$target"

for item in "${tunes[@]}"; do
        item="${item//[[:space:]]/}"
        file="$file-$item"
done

"$script_dir/scripts/tune.sh" "${tunes[@]}"

"$script_dir/scripts/rebuild.sh" $target
if [[ ! " ${tunes[*]} " =~ " MEASURE_MEMORY " ]]; then
        "$script_dir/scripts/get_lib_size.sh" "benchmarks/obj-${file}.txt"
        #"$script_dir/scripts/get_obj_info.py" "benchmarks/obj-${file}.txt" "benchmarks/obj-${file}.csv"
fi

"$script_dir/scripts/monitor.py" -p $port | \
tee "logs/${file}.log" | \
awk '/^algorithm,ops/{p=1} /^Benchmark complete/{p=0} p' | \
"$script_dir/scripts/gen_csv_files.py" 

mv benchmark_sign.csv "benchmarks/${file}-sign.csv"
mv benchmark_verify.csv "benchmarks/${file}-verify.csv"

