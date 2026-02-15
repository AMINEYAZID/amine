#!/bin/sh

allowed="$@"

for file in *.[a-z]; do
    ext="${file##*.}"
    keep=0
    for a in $allowed; do
        if [ "$ext" = "$a" ]; then
            keep=1
            break
        fi
    done
    if [ $keep -eq 0 ]; then
        mv "$file" trash/
    fi
done
