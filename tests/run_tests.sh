#!/bin/bash
# Checks the scripts and programs against known answers.
# Run from anywhere with: make test   (or: bash tests/run_tests.sh after make)

root=$(cd "$(dirname "$0")/.." && pwd)
sh_dir="$root/01-shell-scripting"
p2="$root/02-ipc-scheduling-deadlock"
p3="$root/03-memory-and-file-allocation"

work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cd "$work" || exit 1

passed=0
failed=0

# check "name" "text that must appear" "actual output"
check()
{
    if [[ "$3" == *"$2"* ]]
    then
        echo "ok    $1"
        passed=$((passed + 1))
    else
        echo "FAIL  $1"
        echo "      expected to find: $2"
        echo "      got: $3"
        failed=$((failed + 1))
    fi
}

echo "== Part 1: shell scripts =="
check "q1 last argument first" "c a b" "$(bash "$sh_dir/q1.sh" a b c)"
check "q2 integer division" "Division = 3.50" "$(printf '7\n2\nn\n' | bash "$sh_dir/q2.sh")"
check "q2 two real numbers" "Sum= 4.0" "$(printf '1.5\n2.5\nn\n' | bash "$sh_dir/q2.sh")"
check "q2 negative number" "Difference = 8" "$(printf '5\n-3\nn\n' | bash "$sh_dir/q2.sh")"
check "q2 division by zero" "Division by zero is not possible" "$(printf '5\n0.0\nn\n' | bash "$sh_dir/q2.sh")"

mkdir -p files/sub
printf 'hello' > "files/a b.txt"
printf 'abc' > files/sub/c.txt
check "q3 size, name with a space" "past week: 8" "$(echo files | bash "$sh_dir/q3.sh")"
check "q4 files per subdirectory" "files/sub: 1" "$(echo files | bash "$sh_dir/q4.sh")"
check "q5 keyword count" "test2.java 3 1 8" "$(cd "$sh_dir/q5_test" && bash ../q5.sh test*.java | tr -s ' ')"
check "q6 word count" "Total occurrences: 5" "$(echo linux | bash "$sh_dir/q6.sh" "$sh_dir/q6_test.txt")"

cp "$sh_dir/q7_text.txt" q7.txt
out=$(printf 'Linux\nUnix\n' | bash "$sh_dir/q7.sh" q7.txt)
check "q7 whole words replaced" "I love Unix" "$out"
check "q7 partial words kept" "LinuxOS is popular." "$out"

check "q8 different weekdays" "NO MATCH" "$(bash "$sh_dir/q8.sh" 01/01/2024 02/01/2024)"
check "q8 same weekday" "Monday MATCH" "$(bash "$sh_dir/q8.sh" 01/01/2024 08/01/2024 | xargs)"
check "q8 invalid date" "Invalid date" "$(bash "$sh_dir/q8.sh" 99/99/2000 45/13/2001)"
check "q9 factorial" "Factorial of 25 = 15511210043330985984000000" "$(echo 25 | bash "$sh_dir/q9.sh")"
check "q9 negative number" "non-negative" "$(echo -3 | bash "$sh_dir/q9.sh")"

for i in 1 2 3 4 5
do
    echo "v$i" > note.txt
    bash "$sh_dir/q10.sh" note.txt > /dev/null
done
check "q10 keeps all versions" "v1 v2 v3 v4 v5" "$(cat my-deleted-files/note* | sort | xargs)"

echo
echo "== Part 2: IPC, scheduling, deadlock =="
# these programs sleep most of the time, so start them all together and wait once
"$p2/q1/pipe_sync_q1" > q1.txt &
echo 10 | "$p2/q2/part_a_q2" > q2a.txt &
echo 10 | "$p2/q2/part_b_q2" > q2b.txt &
"$p2/q3/c_pipe/broadcast_pipe_q3" > q3c.txt &

for i in 1 2 3
do
    timeout 60 "$p2/q3/a_fifo/listener_q3" $i > "listener$i.txt" &
done
timeout 60 "$p2/q3/a_fifo/broadcaster_q3" > broadcaster.txt &

# the programs always use key 1234, so do not touch a queue that is already there
queue_busy=no
if ipcs -q | grep -qi '0x000004d2'
then
    queue_busy=yes
else
    printf 'hi there\n' | timeout 20 "$p2/q3/b_msgqueue/receiver_q3" > receiver.txt &
    printf 'hello\nbye\n' | timeout 20 "$p2/q3/b_msgqueue/caller_q3" > caller.txt &
fi
wait

check "q1 Y gets x" "Y: got x = 100" "$(cat q1.txt)"
check "q1 X gets y" "X: got y = 200" "$(cat q1.txt)"
check "q2a both children finish" "10 iterations each" "$(cat q2a.txt)"

# Y may print iteration i only after X has printed iteration i-1
order=$(awk '/iteration/ { n = $NF
    if ($0 ~ /X \(id/) x = n
    else if (n - 1 > x) bad = 1
    lines++ }
    END { print (bad || lines != 20) ? "wrong order" : "order kept" }' q2b.txt)
check "q2b Y never overtakes X" "order kept" "$order"

sed 's/listener [0-9]//' listener1.txt > l1.txt
sed 's/listener [0-9]//' listener2.txt > l2.txt
sed 's/listener [0-9]//' listener3.txt > l3.txt
check "q3a listener hears update 5" "got -> Update 5" "$(cat listener2.txt)"
check "q3a all hear the same" "same" "$(cmp -s l1.txt l2.txt && cmp -s l1.txt l3.txt && echo same)"

if [[ $queue_busy == yes ]]
then
    echo "skip  q3b (a message queue with key 1234 already exists)"
else
    check "q3b caller hears the reply" "Receiver: hi there" "$(cat caller.txt)"
    check "q3b receiver sees the hang up" "Caller hung up" "$(cat receiver.txt)"
fi

check "q3c every listener hears round 6" "3" "$(grep -c 'got: Weather broadcast number 6' q3c.txt)"

out=$("$p2/q4/scheduler_q4" "$p2/q4/jobs.txt")
check "q4 FCFS average" "FCFS                        123.12     160.38" "$out"
check "q4 Priority average" "Non-preemptive Priority     107.75     145.00" "$out"
check "q4 Round Robin average" "Round Robin (slice 16)      111.12     148.38" "$out"

# job 2 arrives exactly when the first slice of job 1 ends, so job 2 goes first
printf '1 1 0 32 -1\n2 1 16 5 -1\n' > tie.txt
check "q4 Round Robin tie" "Round Robin (slice 16)      2.50" "$("$p2/q4/scheduler_q4" tie.txt)"

bad=0
for seed in $(seq 1 50)
do
    "$p2/q5/bankers_q5" "$p2/q5/input.txt" "$seed" | grep -q "All 3 processes finished." || bad=$((bad + 1))
done
check "q5 50 seeds, no deadlock" "0 bad" "$bad bad"

echo
echo "== Part 3: memory, page replacement, file allocation =="
for item in prob1/memory_allocation prob2/lru prob3/fifo prob4/lfu
do
    folder=$(dirname "$item")
    "$p3/$item" > out.txt
    check "$folder matches output.txt" "same" "$(cmp -s out.txt "$p3/$folder/output.txt" && echo same)"
done

# create report=4, photo=6, notes=3, delete photo, create big=5, show the table, exit
session='1\nreport\n4\n1\nphoto\n6\n1\nnotes\n3\n4\nphoto\n1\nbig\n5\n2\n5\n'
check "prob5 freed blocks are reused" "6, 7, 8, 9, 10" "$(printf "$session" | "$p3/prob5/indexed_allocation")"
check "prob6 freed blocks are reused" "4 -> 5 -> 6 -> 7 -> 8 -> NULL" "$(printf "$session" | "$p3/prob6/linked_allocation")"

echo
echo "$passed passed, $failed failed"
[[ $failed -eq 0 ]]
