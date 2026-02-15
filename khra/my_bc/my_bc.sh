#!/bin/sh

evaluate_expression() {
    local expr="$1"
    echo $(( $expr ))
}

if [ $# -gt 0 ]; then
    evaluate_expression "$1"
    exit 0
fi

while IFS= read -r line; do
    if [ -n "$line" ]; then
        evaluate_expression "$line"
    fi
done
