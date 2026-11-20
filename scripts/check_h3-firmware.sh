#!/usr/bin/env bash

do_check()
{
    local maxsize=139264
    local filesize

    filesize=$(wc -c < "$1")

    if (( filesize > maxsize )); then
        printf '\033[33m[%s is too big for SPI Flash -> %s]\033[0m\n' "$1" "$filesize"

        rm -f -- "$1"
        ls -al -- "$1.gz"

        if [[ ! -f "$1.gz" ]]; then
            printf '\033[31m[Error: %s.gz does not exist]\033[0m\n' "$1"
            return 1
        fi

        filesize=$(wc -c < "$1.gz")

        if (( filesize > maxsize )); then
            printf '\033[31m[Error: %s.gz is too big for SPI Flash -> %s]\033[0m\n' "$1" "$filesize"
        fi
    else
        ls -al -- "$1"
    fi
}

cd .. || exit 1

find . -name '*.uImage' -type f | wc -l

while IFS= read -r -d '' file; do
    do_check "$file"
done < <(find . -name '*.uImage' -type f -print0 | sort -z)

find . -name '*.uImage' -type f | wc -l

cd - > /dev/null || exit 1

