#!/bin/bash

trash="my-deleted-files"

mkdir -p "$trash"

# Clear deleted files
if [[ "$1" == "-cl" ]]
then
    read -p "Are you sure you want to clear all deleted files? (y/n): " ans

    if [[ "$ans" == "y" || "$ans" == "Y" ]]
    then
        find "$trash" -mindepth 1 -delete
        echo "All deleted files cleared."
    else
        echo "Cancelled."
    fi

    exit
fi

# Check if a file was given
if [[ $# -eq 0 ]]
then
    echo "Usage: $0 file1 [file2 ...]"
    exit 1
fi

# Process files
for file in "$@"
do
    if [[ ! -f "$file" ]]
    then
        echo "$file does not exist."
        continue
    fi

    filename=$(basename "$file")
    name="${filename%.*}"
    ext=".${filename##*.}"

    # No extension, e.g. Makefile
    if [[ "$filename" != *.* ]]
    then
        ext=""
    fi

    # First deletion
    if [[ ! -e "$trash/$filename" && ! -e "$trash/${name}0$ext" ]]
    then
        mv "$file" "$trash/$filename"
        echo "$file moved to recycle bin."
        continue
    fi

    # Existing file becomes version 0
    if [[ -e "$trash/$filename" ]]
    then
        mv "$trash/$filename" "$trash/${name}0$ext"
    fi

    # Find next version
    version=1

    while [[ -e "$trash/${name}${version}$ext" ]]
    do
        ((version++))
    done

    # Move new file
    mv "$file" "$trash/${name}${version}$ext"

    echo "$file moved as ${name}${version}$ext"
done
