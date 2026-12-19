# Builds every C program in parts 2 and 3 next to its source file.
#   make         compile everything
#   make test    compile, then run tests/run_tests.sh
#   make clean   delete the compiled programs

CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11

P2 = 02-ipc-scheduling-deadlock
P3 = 03-memory-and-file-allocation

PART2 = $(P2)/q1/pipe_sync_q1 \
        $(P2)/q2/part_a_q2 \
        $(P2)/q2/part_b_q2 \
        $(P2)/q3/a_fifo/broadcaster_q3 \
        $(P2)/q3/a_fifo/listener_q3 \
        $(P2)/q3/b_msgqueue/caller_q3 \
        $(P2)/q3/b_msgqueue/receiver_q3 \
        $(P2)/q3/c_pipe/broadcast_pipe_q3 \
        $(P2)/q4/scheduler_q4 \
        $(P2)/q5/bankers_q5

# these folders have their own Makefile
PART3 = $(wildcard $(P3)/prob*)

all: $(PART2) part3

$(PART2): %: %.c
	$(CC) $(CFLAGS) $< -o $@

part3:
	@for dir in $(PART3); do $(MAKE) --no-print-directory -C $$dir || exit 1; done

test: all
	bash tests/run_tests.sh

clean:
	rm -f $(PART2)
	@for dir in $(PART3); do $(MAKE) --no-print-directory -C $$dir clean; done

.PHONY: all part3 test clean
