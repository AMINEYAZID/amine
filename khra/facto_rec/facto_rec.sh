#!/bin/sh

factorial()
{
    local n=$1
    if [ $n -eq 0  ];then
        echo 1
    else
        local prev=$(factorial $((n-1)))
        echo $((n * prev))
    fi 
}

if [ $# -ne 1 ];then
    exit 1
fi
factorial $1
