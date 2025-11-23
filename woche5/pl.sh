#!/bin/sh

count_mode=0
line_number=1
# weil wir die shift Funktion noch nicht in der Vorlesung hatten
argc=$#
argv1=$1

if [ "$1" = "-c" ]; then
    count_mode=1
    ((argc--))
    argv1=$2
fi

if [ $argc -eq 0 ]; then
    :
elif [ $argc -eq 1 ]; then
    if [ -f "$argv1" ]; then
        exec < "$argv1"
    else
        echo "$0: Datei '$argv1' nicht gefunden oder kein Zugriff." >&2
        exit 1
    fi
else
    echo "$0: Falsche Anzahl an Argumenten" >&2
    exit 1
fi

while IFS= read line; do
    if [ $count_mode -eq 1 ]; then
        char_count=$(($(echo "$line" | wc -m) - 1))
        echo "$line_number $char_count"
    else
        echo "$line_number $line"
    fi
    ((line_number++))
done
