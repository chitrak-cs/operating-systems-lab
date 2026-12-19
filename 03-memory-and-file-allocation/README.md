# Part 3: Memory, page replacement and file allocation

Plain C for Linux. Every problem folder has its own `Makefile`, so in any folder you can type

```bash
make          # compile
make run      # compile and run
make clean    # delete the compiled program
```
(or compile by hand with `gcc -Wall -Wextra -std=c11 file.c -o name`).

```
03-memory-and-file-allocation/
├── prob1/memory.c              Memory allocation: first fit / best fit / worst fit
├── prob2/lru.c                 LRU page replacement (2 methods, 5 and 6 frames)
├── prob3/fifo.c                FIFO page replacement (4 and 7 frames)
├── prob4/lfu.c                 LFU page replacement (2 methods, 4 frames)
├── prob5/indexed_allocation.c  Indexed file allocation simulator (menu)
└── prob6/linked_allocation.c   Linked file allocation simulator (menu)
```
Problems 1-4 are not interactive and not random: you get exactly the output shown below
(every folder also has an `output.txt` with the complete output).
Problems 5-6 are menu driven, you type the input.

The page reference string used in problems 2-4 is
`9, 10, 11, 7, 12, 8, 7, 6, 12, 5, 4, 3, 10, 11, 12, 4, 5, 6, 9, 4, 5` (21 references).

---

## Problem 1 - First fit, best fit, worst fit

Memory is 0001 to 9999. P0 (800 @100), P1 (300 @1210), P2 (550 @1870), P3 (700 @2520) are
already there. P4 (350), P5 (500), P6 (150) arrive one by one in four different orders:
(a) P4 P5 P6, (b) P6 P5 P4, (c) P5 P4 P6, (d) P6 P4 P5.

```bash
cd prob1
make run          # or: gcc memory.c -o memory_allocation && ./memory_allocation
```
The program prints the full memory map (processes and holes) at the start and after each
process is accommodated, for 3 strategies x 4 orders = 12 runs (about 850 lines, so use
`./memory_allocation | less` or look in `output.txt`).

**Sample (first fit, order a) - after P4 is accommodated:**
```
After P4 (350 bytes) is accommodated
---------------------------------------------------------------
Block      Start        End          Size(bytes)
---------------------------------------------------------------
HOLE       0001         0099         99
P0         0100         0899         800
HOLE       0900         1209         310
P1         1210         1509         300
P4         1510         1859         350
HOLE       1860         1869         10
P2         1870         2419         550
HOLE       2420         2519         100
P3         2520         3219         700
HOLE       3220         9999         6780
---------------------------------------------------------------
```
**Where every process ends up (start address) - all 12 combinations:**

| Strategy | Order | P4 | P5 | P6 |
|---|---|---|---|---|
| First fit | a, b, c, d (all same) | 1510 | 3220 | 0900 |
| Best fit  | a, b, c, d (all same) | 1510 | 3220 | 0900 |
| Worst fit | (a) P4 P5 P6 | 3220 | 3570 | 4070 |
| Worst fit | (b) P6 P5 P4 | 3870 | 3370 | 3220 |
| Worst fit | (c) P5 P4 P6 | 3720 | 3220 | 4070 |
| Worst fit | (d) P6 P4 P5 | 3370 | 3720 | 3220 |

First fit and best fit give the same placement here, because the first big-enough hole is
also the tightest one. Worst fit always picks the huge hole at 3220, so the order of
arrival decides the addresses, and it leaves the small holes (like the 360 and 310 byte
ones) unused. Every process fits in every case (no "could NOT be accommodated" message).

---

## Problem 2 - LRU page replacement

Two methods for finding the victim: **timestamp** (every frame remembers when it was last
used, victim = smallest time) and **stack** (ordered list, front = least recently used).
Both are run with 5 and 6 frames.

```bash
cd prob2
make run          # or: gcc lru.c -o lru && ./lru
```
**Sample (timestamp method, 5 frames - first rows):**
```
Page    Frame1   Frame2   Frame3   Frame4   Frame5   Result      Victim
9       9        -        -        -        -        FAULT       -
10      9        10       -        -        -        FAULT       -
...
8       8        10       11       7        12       FAULT       9
7       8        10       11       7        12       HIT         -
6       8        6        11       7        12       FAULT       10
...
Total page references : 21
Page hits             : 5
Page faults           : 16
```
**Comparison printed at the end:**
```
Method                       5 frames   6 frames
Timestamp                    16         14
Stack                        16         14
Both methods give the same faults (they are the same algorithm).
Going from 5 to 6 frames removed 2 page faults.
```
In the stack method the columns show the pages in LRU -> MRU order (not the physical
frame positions), but the hits, faults and victims are the same as in the timestamp method.

---

## Problem 3 - FIFO page replacement

```bash
cd prob3
make run          # or: gcc fifo.c -o fifo && ./fifo
```
**Result:** 4 frames -> **17 faults** (4 hits), 7 frames -> **14 faults** (7 hits).
```
COMPARISON: 4 frames -> 17 faults,  7 frames -> 14 faults
```
The oldest page is replaced no matter how often it was used. For example with 4 frames
page 12 gets a hit, but it is still thrown out soon after (it was the oldest page in
memory) and has to be loaded again later.

---

## Problem 4 - LFU page replacement (4 frames)

Two methods for finding the victim: **frequency counter + linear search** (look through
all frames for the smallest count) and **frequency-ordered list** (list kept sorted, the
first entry is the victim). If two pages have the same count, the one used longer ago is
removed.

```bash
cd prob4
make run          # or: gcc lfu.c -o lfu && ./lfu
```
**Sample (counter method - first rows):**
```
Page    Frame1   Frame2   Frame3   Frame4   Result      Victim
9       9        -        -        -        FAULT       -
...
7       9        10       11       7        FAULT       -
12      12       10       11       7        FAULT       9
8       12       8        11       7        FAULT       10
7       12       8        11       7        HIT         -
```
**Result:** both methods give **18 faults** (3 hits). LFU is worse than LRU/FIFO here,
because pages that were used a lot early on (12, 7) stay in memory even when they are not
needed any more.

Summary of problems 2-4 for this reference string:

| Algorithm | Frames | Page faults |
|---|---|---|
| LRU  | 5 / 6 | 16 / 14 |
| FIFO | 4 / 7 | 17 / 14 |
| LFU  | 4     | 18 |

---

## Problem 5 - Indexed file allocation

One block of every file is its **index block** which stores the numbers of the data
blocks. A file with 4 data blocks takes 5 disk blocks. The disk has 50 blocks (0-49) and
blocks are given from the lowest free number.

```bash
cd prob5
make run          # or: gcc indexed_allocation.c -o indexed_allocation && ./indexed_allocation
```
Menu: `1` create a file (asks name and number of data blocks), `2` show the file table,
`3` show the disk block status, `4` delete a file, `5` exit.

**Sample session** (create report=4, photo=6, notes=3 blocks; delete photo; create big=5 blocks):
```
File 'report' allocated successfully.
Index block: 0
Data blocks: 1 -> 2 -> 3 -> 4

File 'photo' allocated successfully.
Index block: 5
Data blocks: 6 -> 7 -> 8 -> 9 -> 10 -> 11

File 'notes' allocated successfully.
Index block: 12
Data blocks: 13 -> 14 -> 15

File 'photo' deleted successfully.
Its index block and data blocks are now free.

File 'big' allocated successfully.         <- reuses the blocks that photo freed
Index block: 5
Data blocks: 6 -> 7 -> 8 -> 9 -> 10

================ INDEXED FILE ALLOCATION TABLE ================
File Name          Index Block     Data Blocks
----------------------------------------------------------------
report             0               1, 2, 3, 4
big                5               6, 7, 8, 9, 10
notes              12              13, 14, 15
----------------------------------------------------------------
```
Error messages you can see: `A file with this name already exists.`, `Invalid number of
blocks.`, `Not enough free disk blocks.` (it tells how many were required and available),
`File 'x' not found.`, `File table is full.`

---

## Problem 6 - Linked file allocation

Every block stores the number of the **next** block of the file (`NULL` at the end). The
file table only keeps the start and end block. No index block is needed, so a file of 4
blocks takes exactly 4 disk blocks.

```bash
cd prob6
make run          # or: gcc linked_allocation.c -o linked_allocation && ./linked_allocation
```
The menu is the same as in problem 5.

**Sample session** (same steps as in problem 5):
```
File 'report' allocated successfully.
Start block: 0
End block: 3
Block chain: 0 -> 1 -> 2 -> 3 -> NULL

File 'photo' allocated successfully.
Start block: 4
End block: 9
Block chain: 4 -> 5 -> 6 -> 7 -> 8 -> 9 -> NULL

File 'notes' allocated successfully.
Start block: 10
End block: 12
Block chain: 10 -> 11 -> 12 -> NULL

File 'photo' deleted successfully.
All blocks in its linked chain are now free.

File 'big' allocated successfully.
Start block: 4
End block: 8
Block chain: 4 -> 5 -> 6 -> 7 -> 8 -> NULL

================ LINKED FILE ALLOCATION TABLE ================
File Name          Start        End          Blocks       Block Chain
--------------------------------------------------------------------------
report             0            3            4            0 -> 1 -> 2 -> 3 -> NULL
big                4            8            5            4 -> 5 -> 6 -> 7 -> 8 -> NULL
notes              10           12           3            10 -> 11 -> 12 -> NULL
--------------------------------------------------------------------------
```
Option `3` (disk status) shows every block with its pointer, for example
`Block  0: OCCUPIED, next block = 1` and `Block  3: OCCUPIED, next block = NULL`.
To see a file whose blocks are scattered: create three small files, delete the middle one,
then create a file that is bigger than the hole - it will use the freed blocks first and
then continue after the last file.
