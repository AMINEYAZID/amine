#!/bin/sh

if [ $# -ne 2 ]; then
    exit 1
fi

file="$1"
line="$2"

if [ ! -f "$file" ]; then
    exit 1
fi

case "$line" in
    *[!0-9]* | "") exit 1 ;;
esac

nb_lines=$(wc -l < "$file" 2>/dev/null)
if [ -z "$nb_lines" ]; then
    exit 1
fi

if [ "$line" -lt 1 ] || [ "$line" -gt "$nb_lines" ]; then
    exit 1
fi

target=$(head -n "$line" "$file" | tail -n 1)

col2=$(printf '%s' "$target" | cut -d ';' -f2)
col3=$(printf '%s' "$target" | cut -d ';' -f3)

printf '%s is %s\n' "$col2" "$col3"

exit 0

