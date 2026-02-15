#!/bin/sh

FILENAME="default"
NUMBER=1
EXTENSION="txt"

usage() {
    echo "Usage: $0 [-f FILENAME|--filename FILENAME] [-n NUMBER|--number NUMBER] [-e EXTENSION|--extension EXTENSION]"
    exit 1
}

while [ $# -gt 0 ]; do
    case "$1" in
        -f|--filename)
            if [ -z "$2" ]; then
                exit 1
            fi
            FILENAME="$2"
            shift 2
            ;;
        -n|--number)
            if [ -z "$2" ]; then
                exit 1
            fi
            NUMBER="$2"
            shift 2
            ;;
        -e|--extension)
            if [ -z "$2" ]; then
                exit 1
            fi
            EXTENSION="$2"
            shift 2
            ;;
        *)
            exit 1
            ;;
    esac
done

i=1
while [ $i -le $NUMBER ]; do
    touch -- "${FILENAME}-${i}.${EXTENSION}"
    i=$((i + 1))
done
