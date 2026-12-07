#!/usr/bin/env bash

if [[ "$#" -ne "1" ]]; then
        echo "Usage: $0 <output>" >&2
        exit 1
fi

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

out="$1"

cd "$script_dir/.."
. "$HOME/esp/esp-idf/export.sh"
idf.py size-components > "$out"
