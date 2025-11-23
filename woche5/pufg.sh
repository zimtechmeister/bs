#!/bin/sh

if [ $# -eq 0 ]; then
    while IFS= read -r input; do
        echo "$input" | ./euig.sh | while IFS= read -r group_line; do
            user=$(echo "$group_line" | cut -d' ' -f2)
            if ! grep -q "^${user}" /etc/passwd; then
                echo "$user $input"
            fi
        done
    done
elif [ $# -eq 1 ]; then
    if [ -f "$1" ]; then
        ./euig.sh "$1" | while IFS= read -r group_line; do
            user=$(echo "$group_line" | cut -d' ' -f2)
            if ! grep -q "^${user}" /etc/passwd; then
                echo "$user $1"
            fi
        done
    else
        echo "$0: Datei '$1' nicht gefunden oder kein Zugriff." >&2
        exit 1
    fi
else
    echo "$0: Falsche Anzahl an Argumenten" >&2
    exit 1
fi
