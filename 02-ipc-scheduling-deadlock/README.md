# Part 2: IPC, scheduling and deadlock

Everything here is plain C for Linux. Compile with `gcc`, no extra libraries needed.
You can also run `make` in the main folder of the repo to compile everything at once.

```
02-ipc-scheduling-deadlock/
├── q1/pipe_sync_q1.c            Q1  - X and Y share x, y using pipes
├── q2/part_a_q2.c               Q2a - two children, random sleeping
├── q2/part_b_q2.c               Q2b - Y waits for X (pipe signal)
├── q3/a_fifo/                   Q3a - weather broadcast, FIFO
│   ├── broadcaster_q3.c
│   └── listener_q3.c
├── q3/b_msgqueue/               Q3b - telephone call, message queue
│   ├── caller_q3.c
│   └── receiver_q3.c
├── q3/c_pipe/broadcast_pipe_q3.c  Q3c - broadcaster + listeners that talk back, pipes
├── q4/scheduler_q4.c + jobs.txt Q4  - FCFS / Priority / Round Robin scheduler
└── q5/bankers_q5.c + input.txt  Q5  - Banker's algorithm
```

> Every sample output below was produced by really running the programs.
> Things that are random (process ids, sleep times, weather, Q5 requests) will be
> different on your machine, the *pattern* is what matters.

---

## Q1 - Sharing x and y with pipes

**Idea:** after `fork()` the parent (X) and child (Y) have separate copies of every variable,
so we send the values through two pipes (one per direction). `read()` waits when a pipe is
empty, so "Y must not read x before X has written it" is handled automatically.

```bash
cd q1
gcc pipe_sync_q1.c -o pipe_sync_q1
./pipe_sync_q1
```

**Sample output** (Y writes y at once, then waits ~2 seconds for X):
```
X: doing some work first
Y: writing y = 200
Y: waiting to read x
X: writing x = 100
X: waiting to read y
X: got y = 200
Y: got x = 100
```
The first two lines can swap places, but "Y: got x" always comes after "X: writing x".

---

## Q2 - Two children with N iterations

### (a) Random sleeping
```bash
cd q2
gcc part_a_q2.c -o part_a_q2
./part_a_q2
# type: 10      (N must be >= 10)
```
**Sample output** (the order changes on every run):
```
Enter N (>= 10): X (id 54484) iteration 1
Y (id 54485) iteration 1
Y (id 54485) iteration 2
X (id 54484) iteration 2
X (id 54484) iteration 3
Y (id 54485) iteration 3
...
both X and Y are done, 10 iterations each
```
To get a different interleaving, change `x_max_sleep` and `y_max_sleep` (the maximum sleep in
microseconds) at the top of `main()`. E.g. `x_max_sleep = 10000` and `y_max_sleep = 900000` makes X
race through most of its iterations before Y does a few.

### (b) Y must not start iteration i before X finished iteration i-1
```bash
gcc part_b_q2.c -o part_b_q2
./part_b_q2
# type: 10
```
**Sample output** (the tail of a run - Y is never ahead of X):
```
...
Y (id 54490) iteration 8
X (id 54489) iteration 9
Y (id 54490) iteration 9
X (id 54489) iteration 10
Y (id 54490) iteration 10
both X and Y are done, Y was always behind X
```
X sends one byte through a pipe after each iteration; Y reads one byte before each
iteration after the first, so it waits whenever it is about to overtake X.

---

## Q3 - IPC applications (different mechanism for each)

### (a) Weather broadcast - FIFO (named pipe)
One FIFO per listener (`weather_fifo_1/2/3`), because data read from a FIFO disappears
and one shared FIFO would give each update to only one listener.
**Start the listeners first** - opening a FIFO for writing waits for a reader.

```bash
cd q3/a_fifo
gcc broadcaster_q3.c -o broadcaster_q3
gcc listener_q3.c -o listener_q3
```
Open **4 terminals** in `q3/a_fifo`:
```bash
./listener_q3 1      # terminal 1
./listener_q3 2      # terminal 2
./listener_q3 3      # terminal 3
./broadcaster_q3     # terminal 4 (last)
```
**Broadcaster terminal:**
```
waiting for listener 1...
listener 1 connected
waiting for listener 2...
listener 2 connected
waiting for listener 3...
listener 3 connected
sent: Update 1: 29 C, humidity 34%, Windy
sent: Update 2: 29 C, humidity 45%, Cloudy
...
sent: Update 5: 15 C, humidity 66%, Stormy
broadcast finished
```
**Each listener terminal** (all three show the same updates):
```
listener 2 waiting for the broadcaster...
listener 2 connected
listener 2 got -> Update 1: 29 C, humidity 34%, Windy
listener 2 got -> Update 2: 29 C, humidity 45%, Cloudy
...
listener 2: broadcast is over
```
The broadcaster deletes the FIFO files when it finishes.

### (b) Telephone conversation - Message queue
Both programs use the same queue (key 1234). Message type 1 = caller -> receiver,
type 2 = receiver -> caller. Whoever types `bye` ends the call.

```bash
cd q3/b_msgqueue
gcc caller_q3.c -o caller_q3
gcc receiver_q3.c -o receiver_q3
```
Open **2 terminals**:
```bash
./receiver_q3        # terminal 1 (start first)
./caller_q3          # terminal 2
```
**Caller terminal** (you type the text after the prompts):
```
Call started. type your message and press enter. type bye to hang up
Caller: hello
Receiver: hi there
Caller: how are you
Receiver: fine
Caller: bye
You hung up
```
**Receiver terminal:**
```
Waiting for a call...
Caller: hello
Receiver: hi there
Caller: how are you
Receiver: fine
Caller: bye
Caller hung up
```
The receiver removes the queue at the end. If a run was killed with Ctrl+C, clean up with
`ipcrm -Q 1234`.

### (c) Broadcaster + listeners that may talk back - Pipes
The broadcaster is the parent and forks 3 listeners, with two pipes per listener (one
down, one up). A listener replies only about half of the time, so the broadcaster reads
the "up" pipes in non-blocking mode and never gets stuck.

```bash
cd q3/c_pipe
gcc broadcast_pipe_q3.c -o broadcast_pipe_q3
./broadcast_pipe_q3
```
**Sample output** (who replies is random):
```
Broadcaster sent round 1
   Listener 2 got: Weather broadcast number 1
   Listener 3 got: Weather broadcast number 1
   Listener 1 got: Weather broadcast number 1
Broadcaster heard: Listener 1 says thanks for round 1
Broadcaster sent round 2
   Listener 1 got: Weather broadcast number 2
...
Broadcaster heard nothing this round
...
done
```
(When the output goes to a terminal the lines come in this natural order; when it is
piped, the buffered lines of the listeners may be grouped together.)

---

## Q4 - Scheduler (FCFS, Non-preemptive Priority, Round Robin q=16)

Input file `jobs.txt` has 8 job profiles, one per line:
`<job-id priority arrival-time CPU-burst I/O-burst CPU-burst ... -1>`
(lower priority number = higher priority).

```bash
cd q4
gcc scheduler_q4.c -o scheduler_q4
./scheduler_q4 jobs.txt
```
It prints one table per algorithm, then a comparison table. The output is not random,
you will get exactly this:

```
===== Comparison of each process =====
        ----- Waiting time -----   --- Turnaround time ---
Job     FCFS   Priority   RR        FCFS   Priority   RR
1       127    115        141       167    155        181
2       125    38         139       170    83         184
3       41     159        28        51     169        38
4       151    74         145       216    139        210
5       144    175        90        189    220        135
6       90     35         63        95     40         68
7       135    93         157       193    151        215
8       172    173        126       202    203        156

===== Comparison of averages =====
Algorithm                   Avg Wait   Avg Turnaround
FCFS                        123.12     160.38
Non-preemptive Priority     107.75     145.00
Round Robin (slice 16)      111.12     148.38
```
**Reading the result:** for this job set Non-preemptive Priority gives the lowest average
waiting and turnaround time, Round Robin is close behind, and FCFS is the worst because
short jobs get stuck behind long ones. Round Robin helps the short job 3 a lot
(waiting 28 against 159 in Priority) but the long jobs finish later.

Definitions used: turnaround = finish - arrival; waiting = turnaround - total CPU - total
I/O time (time spent in the ready queue). I/O is assumed to run in parallel for every job.

In Round Robin, if a job's slice ends at the same moment as another job becomes ready, the
newly ready job goes first.

---

## Q5 - Banker's algorithm

Input file `input.txt`:
```
4                  <- number of resources
2 4 5 3            <- instances of each resource
3                  <- number of processes
1 1 1 1, 2 3 1 2, 2 2 1 3   <- max need of each process (one group per process)
```
The program makes a random *safe* present situation, then each process in turn makes a
random request (never more than it still needs). For each request it answers whether it
should be granted and prints the safe sequence. A process that has everything it needs
finishes and releases its resources. The run ends when all processes are finished.

```bash
cd q5
gcc bankers_q5.c -o bankers_q5
./bankers_q5 input.txt          # random every time
./bankers_q5 input.txt 7        # 7 = seed, repeats exactly the same run
```
**Sample output** (`./bankers_q5 input.txt 7`):
```
resources = 4, processes = 3, seed = 7

===== Present situation =====
Allocation:
  P0: 0 1 1 0
  P1: 0 1 1 0
  P2: 0 2 0 1
Need:
  P0: 1 0 0 1
  P1: 2 2 0 2
  P2: 2 0 1 2
Available: 2 0 3 2
Present situation as <pid r0 r1 ...> : 0 0 1 1 0, 1 0 1 1 0, 2 0 2 0 1
Present state is SAFE. Safe sequence: P0 -> P2 -> P1

--- Round 1 ---
Request <pid r0 r1 ...> : 0 1 0 0 1
Should the request be granted? YES
Safe sequence: P0 -> P2 -> P1

--- Round 2 ---
Request <pid r0 r1 ...> : 1 0 1 0 2
Should the request be granted? NO - not enough resources available now, P1 has to wait
...
P0 has got everything it needs so it finishes and releases resources
...
===== Final situation =====
...
All 3 processes finished.
```
Possible answers to a request:
- `YES` + safe sequence - granting keeps the system safe.
- `NO - not enough resources available now` - the process has to wait.
- `NO - the state would become unsafe` - enough resources are free, but granting would
  leave no safe order, so the request is refused and undone.
