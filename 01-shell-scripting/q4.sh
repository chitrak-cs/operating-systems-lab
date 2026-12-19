#!/bin/bash

echo "Enter Directory Path:"
read dir

if [[ ! -d "$dir" ]]
then
	echo "Directory does not exist."
	exit 1
fi

total_files=$(find "$dir" -type f | wc -l)
echo
echo "Total number of files: $total_files"

echo
echo "Files in each subdirectory"

while IFS= read -r -d '' subdir
do
	file_count=$(find "$subdir" -maxdepth 1 -type f| wc -l)
	echo "$subdir: $file_count"
done < <(find "$dir" -mindepth 1 -type d -print0)

echo
echo "Files modified within the past week:"
find "$dir" -type f -mtime -7
