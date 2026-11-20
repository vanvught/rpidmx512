#!/usr/bin/env bash

SECONDS=0

maxsize=139264

do_check()
{
    local file="$1"
    local filesize

    filesize=$(wc -c < "$file")

    if (( filesize > maxsize )); then
        printf '\033[33m[%s is too big for SPI Flash -> %s]\033[0m\n' \
            "$file" "$filesize"

        if [[ ! -f "$file.gz" ]]; then
            printf '\033[31m[Error: %s.gz does not exist]\033[0m\n' \
                "$file"
            return 1
        fi

        filesize=$(wc -c < "$file.gz")

        if (( filesize > maxsize )); then
            printf '\033[31m[Error: %s.gz is too big for SPI Flash -> %s]\033[0m\n' \
                "$file" "$filesize"
            return 1
        fi

        rm -f -- "$file"
        ls -al -- "$file.gz"
    else
        ls -al -- "$file"
    fi
}

# Remove existing firmware images
cd .. || exit 1

find . -type f -name '*.uImage' | wc -l
find . -type f -name '*.uImage' -exec rm -f -- {} +

cd - > /dev/null || exit 1

# Build configurations
array=(
    'PLATFORM=ORANGE_PI'
    'PLATFORM=ORANGE_PI NO_EXT_LED=1'
    'PLATFORM=ORANGE_PI_ONE CONSOLE=CONSOLE_FB'
)

#array=('PLATFORM=ORANGE_PI')
#array=('PLATFORM=ORANGE_PI NO_EXT_LED=1')
#array=('PLATFORM=ORANGE_PI_ONE CONSOLE=CONSOLE_FB')
#array=('PLATFORM=ORANGE_PI_ONE NO_EXT_LED=1')

for i in "${array[@]}"; do
    echo "$i"

    read -r -a args <<< "$i"

    ./makeall_firmware_h3.sh "${args[@]}"

    retVal=$?

    if (( retVal != 0 )); then
        echo "Error"
        exit "$retVal"
    fi
done

# Check generated firmware images
cd .. || exit 1

find . -type f -name 'sofware_version_id.h' -delete

find . -type f -name '*.uImage' | wc -l

errors=0

while IFS= read -r -d '' file; do
    do_check "$file" || errors=1
done < <(find . -type f -name '*.uImage' -print0)

find . -type f -name '*.uImage' | wc -l

cd - > /dev/null || exit 1

echo "$SECONDS"

exit "$errors"