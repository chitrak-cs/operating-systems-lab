# Operating Systems Lab

My operating systems lab work for Linux: Bash scripts, and C programs for process
communication, CPU scheduling, deadlock avoidance, page replacement, and memory and file
allocation. The C programs use only the standard library and Linux system calls.

## What is inside

| Part | Topics | Details |
|---|---|---|
| [`01-shell-scripting`](01-shell-scripting) | ten Bash scripts: arguments, arithmetic, directories, text search, dates, a recycle bin | [README](01-shell-scripting/README.md) |
| [`02-ipc-scheduling-deadlock`](02-ipc-scheduling-deadlock) | pipes, FIFOs, message queues, a CPU scheduler, Banker's algorithm | [README](02-ipc-scheduling-deadlock/README.md) |
| [`03-memory-and-file-allocation`](03-memory-and-file-allocation) | first/best/worst fit, LRU, FIFO, LFU, indexed and linked file allocation | [README](03-memory-and-file-allocation/README.md) |

Each part's README explains every program and shows its output.

```
operating-systems-lab/
├── 01-shell-scripting/             q1.sh to q10.sh and their sample files
├── 02-ipc-scheduling-deadlock/     q1 to q5
├── 03-memory-and-file-allocation/  prob1 to prob6, each with its own Makefile
├── tests/run_tests.sh              checks the programs against known answers
└── Makefile                        builds all the C programs
```

## Requirements

Linux with `bash`, `gcc`, `make` and `bc`. On Ubuntu or Debian:

```bash
sudo apt install build-essential bc
```

## Build and run

```bash
make          # compile every C program next to its source file
make test     # compile, then run all the checks (about 10 seconds)
make clean    # delete the compiled programs
```

Then run any program from its own folder:

```bash
cd 02-ipc-scheduling-deadlock/q4
./scheduler_q4 jobs.txt
```

## Some results

**CPU scheduling**, 8 jobs from [`jobs.txt`](02-ipc-scheduling-deadlock/q4/jobs.txt):

| Algorithm | Average waiting | Average turnaround |
|---|---|---|
| FCFS | 123.12 | 160.38 |
| Non-preemptive priority | 107.75 | 145.00 |
| Round robin (slice 16) | 111.12 | 148.38 |

**Page replacement**, the same 21 page references for each algorithm:

| Algorithm | Frames | Page faults |
|---|---|---|
| LRU | 5 | 16 |
| LRU | 6 | 14 |
| FIFO | 4 | 17 |
| FIFO | 7 | 14 |
| LFU | 4 | 18 |

The frame counts differ, so only the two 4-frame rows (FIFO and LFU) compare directly.

## The algorithms in short

- **FCFS** runs jobs in the order they become ready. **Priority** picks the most important
  ready job and lets its CPU burst finish. **Round robin** gives each job at most 16 time
  units, then sends it to the back of the queue.
- **Banker's algorithm** grants a request only if there is still some order in which every
  process can finish. Otherwise the process has to wait.
- **First fit** takes the first hole that is big enough, **best fit** the smallest one and
  **worst fit** the largest one.
- **LRU** removes the page that was used longest ago, **FIFO** the page that was loaded
  first, and **LFU** the page that was used the fewest times.
- **Indexed allocation** keeps all block numbers of a file in one index block. **Linked
  allocation** stores in each block the number of the next one.

## Tests

`make test` compares the output of the scripts and programs with known answers. It also
runs the pipe, FIFO and message queue programs together, and the Banker's algorithm with
50 different seeds. GitHub Actions runs the same command on every push.

## License

[MIT](LICENSE)
