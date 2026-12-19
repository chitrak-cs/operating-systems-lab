#!/bin/bash

echo "Enter an integer:"
read n

if [[ ! $n =~ ^[0-9]+$ ]]
then
    echo "Please enter a non-negative integer."
    exit 1
fi

# stop bc from breaking long numbers into several lines
export BC_LINE_LENGTH=0

factorial=1

start=$(date +%s%N)

for ((i=1; i<=10#$n; i++))
do
    factorial=$(echo "$factorial * $i" | bc)
done

end=$(date +%s%N)

echo "Factorial of $n = $factorial"

time_taken=$((end - start))

echo "Time taken: $time_taken nanoseconds"
