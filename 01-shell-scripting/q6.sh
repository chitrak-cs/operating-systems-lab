#!/bin/bash

# Check argument
if [[ $# -ne 1 ]]
then
    echo "Usage: $0 <filename>"
    exit 1
fi

file=$1

# Check file
if [[ ! -f "$file" ]]
then
    echo "File does not exist."
    exit 1
fi

# Get word from user
echo "Enter the word to search:"
read word

line_no=0
total=0

while IFS= read -r line || [[ -n "$line" ]]
do
    ((line_no++))

    count=$(echo "$line" | grep -oi "$word" | wc -l)

    if [[ $count -gt 0 ]]
    then
        echo "Line $line_no : $count occurrence(s)"
        total=$((total + count))
    fi

done < "$file"

if [[ $total -eq 0 ]]
then
    echo "Word not found."
else
    echo "Total occurrences: $total"
fi
