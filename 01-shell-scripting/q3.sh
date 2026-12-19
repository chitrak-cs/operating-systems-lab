#!/bin/bash

echo "Enter directory path:"
read dir

if [[ ! -d "$dir" ]]
then
	echo "Directory does not exist."
	exit 1
fi

file_count=$(find "$dir" -type f | wc -l)
echo "Total number of files: $file_count"

dir_count=$(find "$dir" -mindepth 1 -type d | wc -l)
echo "Total number of directories: $dir_count"

echo
echo "Files:"
find "$dir" -type f

echo
echo "Directories:"
find "$dir" -mindepth 1 -type d

echo
echo "Files modified in the past week:"
find "$dir" -type f -mtime -7

total_size=0

while IFS= read -r -d '' file
do
	size=$(du -b "$file" | cut -f1)
	total_size=$((total_size + size))
done < <(find "$dir" -type f -mtime -7 -print0)
echo
echo "Total size of files from past week: $total_size"


