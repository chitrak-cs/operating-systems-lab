#!/bin/bash

# Check filename argument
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

# First word
echo "Enter the first word:"
read first

# Second word
echo "Enter the second word:"
read second

echo
echo "Searching for: $first"
echo "Replacement word: $second"
echo "--------------------------------"

# 1. Check exact whole-word match
exact_count=$(grep -ow "$first" "$file" | wc -l)

if [[ $exact_count -gt 0 ]]
then
    echo "Exact match found: $exact_count occurrence(s)"
    
    # Replace only complete words
    sed -i "s/\<$first\>/$second/g" "$file"

    echo "Exact matches have been replaced."
else
    echo "No exact case-sensitive match found."
fi


# 2. Check partial matches

partial_count=$(grep -o "$first" "$file" | wc -l)

if [[ $partial_count -gt 0 ]]
then
    echo
    echo "Partial match(es) exist."
    echo "Partial matches are NOT replaced."

    grep -n "$first" "$file"
fi

# 3. Check case-insensitive match

case_count=$(grep -oi "$first" "$file" | wc -l)

if [[ $case_count -gt 0 ]]
then
    echo
    echo "Case-insensitive match exists."
    echo "Number of case-insensitive occurrences: $case_count"
else
    echo
    echo "No case-insensitive match found."
fi


echo
echo "Final contents of file:"
echo "--------------------------------"

cat "$file"
