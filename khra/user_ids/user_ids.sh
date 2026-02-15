#!/bin/sh

cut -d: -f3 /etc/passwd | sort -u -n -r
