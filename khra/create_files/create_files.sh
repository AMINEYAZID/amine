#!/bin/sh

touch -- " "
chmod 644 " "
touch -- "\\"
chmod 644 "\\"
touch -- "--"
chmod 644 "./--"
touch -- "|"
chmod 644 "|"
touch -- "\""
chmod 644 "\""

touch -- "'"
chmod 644 "'"
f="--\$i*'\"\\"
touch -- "$f"
touch -- "# Exams are fun!"
chmod 644 "# Exams are fun!"

touch -- ";\`kill -9 0\`"
chmod 644 ";\`kill -9 0\`"



for i in $(seq 1 50); do
    mkdir $i
    cd $i
done

touch "farfaraway"
chmod 644 "farfaraway"

