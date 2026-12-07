#!/usr/bin/env bash

set -u
set -e

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if [[ "$#" -ne "1" ]]; then
        echo "Usage $0 <target>" >&2
        exit 1
fi
target="$1"

cd "$script_dir"
. "$HOME/esp/esp-idf/export.sh"

rm sdkconfig > /dev/null 2>&1
idf.py fullclean
idf.py set-target "$target"

cmd="$script_dir/run.sh"

op_tunes=(SIGN_AND_VERIFY NO_SIGN NO_VERIFY)
        ram_tunes=(NORMAL_RAM SMALL_RAM SMALLEST_RAM)
                falcon_levels=(FALCON_1 FALCON_5)

                code_fips_tunes=(NORMAL_CODE SMALL_CODE MILD_CODE)
                        mlkem_levels=(MLKEM_1 MLKEM_3 MLKEM_5)
                        mldsa_levels=(MLDSA_2 MLDSA_3 MLDSA_5)
                                mldsa_small_ram_tunes=(
                                        MLDSA_NO_SMALL_MEM_POLY64 
                                        MLDSA_SMALL_MEM_POLY64) 
                        slh_dsa_hash=(SLHDSA_SHA2 SLHDSA_SHAKE)
                                slh_dsa_size=(SLHDSA_128 SLHDSA_192 SLHDSA_256)
                                        slh_dsa_type=(SLHDSA_FAST SLHDSA_SMALL)

for op in "${op_tunes[@]}"; do
for ram in "${ram_tunes[@]}"; do
        echo "$ram"
        for level in "${falcon_levels[@]}"; do
                echo "$level"
                "$cmd" "$op" "$target" "$ram" "$level"
        done
        for code in "${code_fips_tunes[@]}"; do
                echo "$code"
                for level in "${mlkem_levels[@]}"; do
                        echo "$level"
                        "$cmd" "$op" "$target" "$ram" "$code" "$level"
                done
                for level in "${mldsa_levels[@]}"; do
                        echo "$level"
                        for tune in "${mldsa_small_ram_tunes[@]}"; do
                                echo "$tune"
                                "$cmd" "$op" "$target" "$ram" "$code" "$level" "$tune"
                        done
                done
                for hash in "${slh_dsa_hash[@]}"; do
                        echo "$hash"
                        for size in "${slh_dsa_size[@]}"; do
                                echo "$size"
                                for type in "${slh_dsa_type[@]}"; do
                                        echo "$type"
                                        "$cmd" "$op" "$target" "$ram" "$code" "$hash" "$size" "$type"
                                done
                        done
                done
        done
done
done
