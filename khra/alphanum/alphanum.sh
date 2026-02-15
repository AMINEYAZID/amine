#!/bin/sh

while read -r line; do
    trimmed="${line#"${line%%[![:space:]]*}"}"
    trimmed="${trimmed%"${trimmed##*[![:space:]]}"}"
    
    if [ -z "$trimmed" ]; then
        echo "it is empty"
    elif echo "$trimmed" | grep -q '^[a-zA-Z]*$'; then
        echo "it is a word"
    elif echo "$trimmed" | grep -q '^[0-9]$'; then
        echo "it is a digit"
    elif echo "$trimmed" | grep -q '^[0-9][0-9]*$'; then
        echo "it is a number"
    elif echo "$trimmed" | grep -q '^[a-zA-Z0-9]*$'; then
        echo "it is an alphanum"
    else
        echo "it is too complicated"
        exit 0
    fi
done

exit 0
