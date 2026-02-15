#!/bin/sh

if [ $# -ne 1 ]; then
    echo "Usage: $0 <directory>" >&2
    exit 1
fi

directory="$1"

if [ ! -d "$directory" ]; then
    echo "Error: '$directory' is not a directory" >&2
    exit 1
fi

for file in "$directory"/*; do
    if [ -f "$file" ]; then
        file_output=$(file "$file")
        if echo "$file_output" | grep -q "ASCII"; then
            echo "$file_output"
        fi
    fi
done
