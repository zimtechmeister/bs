#!/bin/sh

if [ $# -eq 0 ]; then
    :
elif [ $# -eq 1 ]; then
    if [ -f "$1" ]; then
        exec < "$1"
    else
        echo "$0: Datei '$1' nicht gefunden oder kein Zugriff." >&2
        exit 1
    fi
else
    echo "$0: Falsche Anzahl an Argumenten" >&2
    exit 1
fi

line_number=1

while IFS= read -r user; do
    users=$(echo "$user" | cut -s -d: -f4 | grep -v '^$')
    counter=1
    current_user=$(echo "$users" | cut -d',' -f"$counter")
    while [ -n "$current_user" ]; do
        echo "$line_number: $current_user"
        ((line_number++))

        ((counter++))
        current_user=$(echo "$users" | cut -s -d',' -f"$counter")
    done
done
