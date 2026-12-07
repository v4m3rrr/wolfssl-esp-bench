#!/usr/bin/env bash

set -u

settings="components/wolfssl/include/user_settings.h"
prefix="TUNE_"

tunes=()


mapfile -t tunes <  \
        <(grep -E "#define *$prefix" "$settings" | sed -E "s|[ /\*]*#define *($prefix[A-Z0-9_]*).*|\1|") 

cmd_name="$0"
tunes_print() {
        for item in "${tunes[@]}"; do
            echo "${item#$prefix}" >&2
        done
}
usage_print() {
        echo "Usage: $cmd_name [help/get] [tune...]" >&2
        echo "Tunes: " >&2
        tunes_print
        echo "Some tunes should not be combined" >&2
}

if [[ "$#" -eq "0" ]]; then
        usage_print
        exit 1
fi

if [[ "$#" -eq "1" ]]; then
        opt="$1"
        case "$opt" in
                "help")
                        usage_print
                        exit 0
                        ;;
                "get")
                        tunes_print
                        exit 0
                        ;;
        esac
        usage_print
        exit 1
fi


tunes_chosen=("$@")
for i in "${!tunes_chosen[@]}"; do
    tunes_chosen[$i]="$prefix${tunes_chosen[$i]}"
done

for tune in "${tunes_chosen[@]}"; do
        matched=0
        for i in "${!tunes[@]}"; do
            if [[ "${tunes[$i]}" == "$tune" ]]; then
                    unset "tunes[$i]"
                    matched=1
            fi

        done
        if [[ "$matched" -ne "1" ]]; then
            usage_print
            exit 1
        fi
done

for item in "${tunes_chosen[@]}"; do
        sed -Ei "s|^[ /*]*(#define *$item).*|\1|" "$settings"
done

for item in "${tunes[@]}"; do
        sed -Ei "s|^[ /*]*(#define *$item)(.*)|/\* \1 \*/|" "$settings"
done
