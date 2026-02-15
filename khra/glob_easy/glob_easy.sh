#!/bin/sh
a=0 
if [ $# -ne 1 ]; then
    echo  "Usage: $0 <directory>" >&2
    exit 1
fi

if [ ! -d "$1" ]; then
    echo "Error: $1 is not a directory" >&2
    exit 1
fi

for file in "$1"/*; do
    if [ -f "$file" ]; then
        filename="${file##*/}"
        
        extension="${filename##*.}"
        
        if [ "$extension" != "$filename" ] && [ ${#extension} -eq 2 ]; then
            case "$extension" in *[0-9]*)
                ;;
            *)
                if [ $a -eq 0 ];then
                    printf "$file"
                    a=1
                else 
                    printf " $file"
                fi
            ;;
    esac
        fi
    fi
done
printf "\n"

