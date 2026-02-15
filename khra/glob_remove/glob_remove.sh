#!/bin/sh

extension="${1:-txt}"

extension="${extension#.}"

files_deleted=0

for file in *."$extension"; do
    if [ -f "$file" ]; then
        rm -- "$file"
        files_deleted=1
    fi
done

if [ $files_deleted -eq 0 ]; then
    exit 1
else
    exit 0
fi
