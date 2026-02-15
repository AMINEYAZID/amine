#!/bin/sed -nf

/<a href=/,/^$/ {
    /class="titlelink"/ {
        s/[\t\r\n]//g

        s/.*href="\([^"]*\)".*class="titlelink"[^>]*>\([^<]*\)<.*/**\2**\
\1\
/

        p
    }
}

