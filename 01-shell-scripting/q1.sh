#!/bin/bash

echo "There are $# arguments."

if [[ $# -eq 0 ]]
then
 exit
fi

echo -n "${!#} "
for((i=1;i<$#;i++))
do
 echo -n "${!i} "
done

echo
