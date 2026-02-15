#!/bin/sh

min=$(($1 / 60))
sec=$(($1 % 60))
echo "$min:$sec"

