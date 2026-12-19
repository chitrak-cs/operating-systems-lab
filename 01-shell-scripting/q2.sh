#!/bin/bash

choice="y"

while [ "$choice" = "y" ] || [ "$choice" = "Y" ]
do
 echo "Enter First Number:"
 read userv1
 echo "Enter Second Number:"
 read userv2

type1=""
 # Integer
if [[ $userv1 =~ ^-?[0-9]+$ ]]
then
    type1="Integer"

# Real number
elif [[ $userv1 =~ ^-?[0-9]+\.[0-9]+$ ]]
then
    type1="Real"

# Character
elif [[ $userv1 =~ ^.$ ]]
then
    type1="Character"

else
   type1="String"

fi

echo "Type of first variable: $type1"

type2=""
 # Integer
if [[ $userv2 =~ ^-?[0-9]+$ ]]
then
    type2="Integer"

# Real number
elif [[ $userv2 =~ ^-?[0-9]+\.[0-9]+$ ]]
then
    type2="Real"

# Character
elif [[ $userv2 =~ ^.$ ]]
then
    type2="Character"

else
   type2="String"

fi

echo "Type of second variable: $type2"

if [[ $type1 == "Integer" && $type2 == "Integer" ]]
then
	echo "Sum=$(echo "($userv1)+($userv2)" | bc)"
	echo "Difference = $(echo "($userv1)-($userv2)" | bc)"
	echo "Product=$(echo "($userv1)*($userv2)" | bc)"
	if [[ $(echo "$userv2 != 0" | bc) -eq 1 ]]
	then
		echo "Division = $(echo "scale=2; ($userv1) / ($userv2)" | bc)"
	else
		echo "Division by zero is not possible"
	fi
elif [[ ($type1 == "Integer" || $type1 == "Real") && ($type2 == "Integer" || $type2 == "Real") ]]
then
	echo "Sum= $(echo "($userv1)+($userv2)" | bc)"
	echo "Difference=$(echo "($userv1)-($userv2)" | bc)"
	echo "Product=$(echo "($userv1)*($userv2)" | bc)"

	if [[ $(echo "$userv2 != 0" | bc) -eq 1 ]]
	then
		echo "Division = $(echo "scale=2; ($userv1) / ($userv2)" | bc)"
	else
		echo "Division by zero is not possible"
	fi
else
	echo "Mathematical Operations not possible"
fi

echo "Reverse Order:"
echo "$userv2 $userv1"


 echo "Do you want to continue? (y/n)"
 read choice
done
echo "Program terminated."

