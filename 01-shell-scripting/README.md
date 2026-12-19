# Part 1: Shell scripting

Ten Bash scripts. Run them from this folder with `bash q1.sh` (or `./q1.sh`). `q2.sh` and
`q9.sh` need `bc`.

| Script | What it does | How to run |
|---|---|---|
| `q1.sh` | counts its arguments and prints the last one first | `bash q1.sh a b c` |
| `q2.sh` | finds the type of two inputs, does arithmetic if both are numbers, prints them in reverse | `bash q2.sh` |
| `q3.sh` | counts files and directories, lists files changed in the past week and their total size | `bash q3.sh` |
| `q4.sh` | counts the files in every subdirectory | `bash q4.sh` |
| `q5.sh` | counts the words `public`, `class` and `int` in four Java files | `bash q5.sh q5_test/*.java` |
| `q6.sh` | counts a word in a file line by line, ignoring upper and lower case | `bash q6.sh q6_test.txt` |
| `q7.sh` | replaces a whole word in a file and reports partial matches | `bash q7.sh copy.txt` |
| `q8.sh` | checks if two birthdays fall on the same day of the week | `bash q8.sh 01/01/2024 08/01/2024` |
| `q9.sh` | factorial of any size, with the time taken | `bash q9.sh` |
| `q10.sh` | recycle bin that keeps every version of a deleted file | `bash q10.sh file.txt` |

## Sample output

### q2.sh (inputs 7 and 2)
```
Type of first variable: Integer
Type of second variable: Integer
Sum=9
Difference = 5
Product=14
Division = 3.50
Reverse Order:
2 7
```

### q5.sh (run inside `q5_test`)
```
File                           public     class      int       
------------------------------ ---------- ---------- ----------
test1.java                     2          1          3         
test2.java                     3          1          8         
test3.java                     0          1          7         
test4.java                     2          1          2         
```
Only whole words count, so `publicValue` in `test4.java` is not a `public`.

### q6.sh (word `Linux`)
```
Line 1 : 2 occurrence(s)
Line 2 : 1 occurrence(s)
Line 3 : 2 occurrence(s)
Total occurrences: 5
```

### q7.sh
This script **changes the file you give it**, so try it on a copy:
```bash
cp q7_text.txt copy.txt
bash q7.sh copy.txt      # type Linux, then Unix
```
`Linux` becomes `Unix`, while `LinuxOS` and `MyLinux` stay as they are.

### q8.sh
```
First birthday  : 01/01/2024 -> Monday
Second birthday : 08/01/2024 -> Monday
MATCH
```

### q9.sh (input 25)
```
Factorial of 25 = 15511210043330985984000000
Time taken: 64216189 nanoseconds
```
The time is different on every run.

### q10.sh
Files are moved to `my-deleted-files` in the current folder. If the same name is deleted
again, the first copy becomes version 0 and later ones get the next number:
```
note.txt moved to recycle bin.
note.txt moved as note1.txt
note.txt moved as note2.txt
```
`bash q10.sh -cl` empties the recycle bin after asking.
