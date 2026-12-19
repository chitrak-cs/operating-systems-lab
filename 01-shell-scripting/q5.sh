#!/bin/bash

if [[ $# -ne 4 ]]
then
    echo "Usage: $0 file1.java file2.java file3.java file4.java"
    exit 1
fi


printf "%-30s %-10s %-10s %-10s\n" \
       "File" "public" "class" "int"

printf "%-30s %-10s %-10s %-10s\n" \
       "------------------------------" \
       "----------" \
       "----------" \
       "----------"


for file in "$@"
do

    public_count=$(grep -ow "public" "$file" | wc -l)

    class_count=$(grep -ow "class" "$file" | wc -l)

    int_count=$(grep -ow "int" "$file" | wc -l)


    # Print result for this file
    printf "%-30s %-10d %-10d %-10d\n" \
           "$file" \
           "$public_count" \
           "$class_count" \
           "$int_count"

done
