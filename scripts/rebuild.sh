#!/usr/bin/env bash

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if [[ "$#" -ne "1" ]]; then
        echo "Usage: $0 <target>" >&2
        exit 1
fi

target="$1"

cd "$script_dir/.."
. "$HOME/esp/esp-idf/export.sh"

#rm sdkconfig > /dev/null 2>&1
#idf.py fullclean
#idf.py set-target "$target"
idf.py build flash -p /dev/ttyUSB0
