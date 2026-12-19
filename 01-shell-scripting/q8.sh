#!/bin/bash

if [[ $# -ne 2 ]]
then
    echo "Usage: $0 DD/MM/YYYY DD/MM/YYYY"
    exit 1
fi

# Convert DD/MM/YYYY to YYYY-MM-DD
date1=$(echo "$1" | awk -F/ '{print $3"-"$2"-"$1}')
date2=$(echo "$2" | awk -F/ '{print $3"-"$2"-"$1}')

# Find day of week
day1=$(date -d "$date1" "+%A" 2>/dev/null)
day2=$(date -d "$date2" "+%A" 2>/dev/null)

if [[ -z "$day1" || -z "$day2" ]]
then
    echo "Invalid date. Use DD/MM/YYYY."
    exit 1
fi

echo "First birthday  : $1 -> $day1"
echo "Second birthday : $2 -> $day2"

if [[ "$day1" == "$day2" ]]
then
    echo "MATCH"
else
    echo "NO MATCH"
fi
