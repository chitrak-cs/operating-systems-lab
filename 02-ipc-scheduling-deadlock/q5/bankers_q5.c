// Q5: Banker's algorithm - safe state check, request handling and safe sequence
// usage: ./bankers_q5 input.txt [seed]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAXR 10     // max resources
#define MAXP 10     // max processes

int resource_count, process_count;
int total_instances[MAXR];          // instances of each resource in the system
int available[MAXR];                // free instances right now
int max_need[MAXP][MAXR];           // most each process will ever need
int allocation[MAXP][MAXR];         // what each process holds now
int need[MAXP][MAXR];               // max_need - allocation
int finished[MAXP];

int safe_order[MAXP];               // safe sequence found by is_safe()
int safe_order_len;


void read_input(char *filename)
{
    FILE *file = fopen(filename, "r");
    char text[2000];
    char *piece;
    int i, j, text_length;

    if (file == NULL)
    {
        printf("cant open %s\n", filename);
        exit(1);
    }

    text_length = fread(text, 1, 1999, file);
    text[text_length] = '\0';
    fclose(file);

    // commas become spaces, so strtok only has to split on whitespace
    for (i = 0; i < text_length; i++)
        if (text[i] == ',')
            text[i] = ' ';

    piece = strtok(text, " \n\t\r");
    resource_count = atoi(piece);

    for (i = 0; i < resource_count; i++)
    {
        piece = strtok(NULL, " \n\t\r");
        total_instances[i] = atoi(piece);
    }

    piece = strtok(NULL, " \n\t\r");
    process_count = atoi(piece);

    for (i = 0; i < process_count; i++)
    {
        for (j = 0; j < resource_count; j++)
        {
            piece = strtok(NULL, " \n\t\r");
            max_need[i][j] = atoi(piece);
        }
    }
}


// prints a table as: pid r0 r1 r2 r3, pid r0 r1 r2 r3, ...
void print_sequence(int table[MAXP][MAXR])
{
    int i, j;
    for (i = 0; i < process_count; i++)
    {
        printf("%d", i);
        for (j = 0; j < resource_count; j++)
            printf(" %d", table[i][j]);
        if (i != process_count - 1)
            printf(", ");
    }
    printf("\n");
}


void print_state()
{
    int i, j;

    printf("Allocation:\n");
    for (i = 0; i < process_count; i++)
    {
        printf("  P%d: ", i);
        for (j = 0; j < resource_count; j++)
            printf("%d ", allocation[i][j]);
        printf("\n");
    }

    printf("Need:\n");
    for (i = 0; i < process_count; i++)
    {
        printf("  P%d: ", i);
        for (j = 0; j < resource_count; j++)
            printf("%d ", need[i][j]);
        printf("\n");
    }

    printf("Available: ");
    for (j = 0; j < resource_count; j++)
        printf("%d ", available[j]);
    printf("\n");
}


void print_safe_order()
{
    int i;
    for (i = 0; i < safe_order_len; i++)
    {
        printf("P%d", safe_order[i]);
        if (i != safe_order_len - 1)
            printf(" -> ");
    }
    printf("\n");
}


// safety algorithm: returns 1 if the state is safe (the order is left in safe_order)
int is_safe()
{
    int work[MAXR];
    int done[MAXP];
    int i, j, can_finish;
    int remaining = 0;
    int found = 1;

    for (j = 0; j < resource_count; j++)
        work[j] = available[j];

    // finished processes do not take part
    for (i = 0; i < process_count; i++)
    {
        done[i] = finished[i];
        if (finished[i] == 0)
            remaining++;
    }

    safe_order_len = 0;

    // keep picking a process whose need fits in work, until none is left
    while (safe_order_len < remaining && found)
    {
        found = 0;
        for (i = 0; i < process_count; i++)
        {
            if (done[i])
                continue;

            can_finish = 1;
            for (j = 0; j < resource_count; j++)
                if (need[i][j] > work[j])
                    can_finish = 0;

            if (can_finish)
            {
                // it runs, finishes and gives back what it holds
                for (j = 0; j < resource_count; j++)
                    work[j] += allocation[i][j];
                done[i] = 1;
                safe_order[safe_order_len++] = i;
                found = 1;
            }
        }
    }

    return safe_order_len == remaining;
}


void calculate_available_and_need()
{
    int i, j, used;

    for (j = 0; j < resource_count; j++)
    {
        used = 0;
        for (i = 0; i < process_count; i++)
            used += allocation[i][j];
        available[j] = total_instances[j] - used;
    }

    for (i = 0; i < process_count; i++)
        for (j = 0; j < resource_count; j++)
            need[i][j] = max_need[i][j] - allocation[i][j];
}


// gives out random instances, never more than a process's max_need
void random_allocation()
{
    int i, j, k, amount, given, space;

    for (i = 0; i < process_count; i++)
        for (j = 0; j < resource_count; j++)
            allocation[i][j] = 0;

    for (j = 0; j < resource_count; j++)
    {
        amount = rand() % (total_instances[j] + 1);
        given = 0;

        while (given < amount)
        {
            i = rand() % process_count;
            if (allocation[i][j] < max_need[i][j])
            {
                allocation[i][j]++;
                given++;
            }

            // stop if no process can take any more of this resource
            space = 0;
            for (k = 0; k < process_count; k++)
                space += max_need[k][j] - allocation[k][j];
            if (space == 0)
                break;
        }
    }
}


// a random request that is not all zeros and never more than the process still needs
void random_request(int pid, int request[])
{
    int j, not_zero = 0;

    while (not_zero == 0)
    {
        for (j = 0; j < resource_count; j++)
        {
            request[j] = rand() % (need[pid][j] + 1);
            if (request[j] != 0)
                not_zero = 1;
        }
    }
}


// the process has everything it needs: it finishes and returns its resources
void finish_process(int pid)
{
    int j;
    printf("\nP%d has got everything it needs so it finishes and releases resources\n", pid);
    for (j = 0; j < resource_count; j++)
    {
        available[j] += allocation[pid][j];
        allocation[pid][j] = 0;
    }
    finished[pid] = 1;
}


// request algorithm: grant only if the resources are free and the new state is safe
void handle_request(int pid, int request[])
{
    int j, enough = 1;

    for (j = 0; j < resource_count; j++)
        if (request[j] > available[j])
            enough = 0;

    if (enough == 0)
    {
        printf("Should the request be granted? NO - not enough resources available now, P%d has to wait\n", pid);
        return;
    }

    // pretend to grant it
    for (j = 0; j < resource_count; j++)
    {
        available[j] -= request[j];
        allocation[pid][j] += request[j];
        need[pid][j] -= request[j];
    }

    if (is_safe())
    {
        printf("Should the request be granted? YES\n");
        printf("Safe sequence: ");
        print_safe_order();
        return;
    }

    // not safe: undo
    for (j = 0; j < resource_count; j++)
    {
        available[j] += request[j];
        allocation[pid][j] -= request[j];
        need[pid][j] += request[j];
    }
    printf("Should the request be granted? NO - the state would become unsafe\n");
}


int main(int argc, char *argv[])
{
    int i, j, seed;
    int tries = 0;
    int safe;
    int round = 0;
    int num_finished = 0;
    int request[MAXR];
    int need_is_zero;

    if (argc < 2)
    {
        printf("usage: ./bankers_q5 input.txt [seed]\n");
        return 0;
    }

    seed = (argc >= 3) ? atoi(argv[2]) : time(NULL);
    srand(seed);

    read_input(argv[1]);
    printf("resources = %d, processes = %d, seed = %d\n", resource_count, process_count, seed);

    // a process that needs more than the whole system has can never finish
    for (i = 0; i < process_count; i++)
    {
        for (j = 0; j < resource_count; j++)
        {
            if (max_need[i][j] > total_instances[j])
            {
                printf("P%d needs more of resource %d than the system has!\n", i, j);
                return 0;
            }
        }
    }

    // make a random present situation, repeat until it is safe
    do
    {
        random_allocation();
        calculate_available_and_need();
        safe = is_safe();
        tries++;
    } while (safe == 0 && tries < 1000);

    if (safe == 0)
    {
        printf("could not make a safe present situation\n");
        return 0;
    }

    printf("\n===== Present situation =====\n");
    print_state();
    printf("Present situation as <pid r0 r1 ...> : ");
    print_sequence(allocation);
    printf("Present state is SAFE. Safe sequence: ");
    print_safe_order();

    // every unfinished process makes a request in turn, until all are finished
    // (round < 1000 only makes sure the program always stops)
    while (num_finished < process_count && round < 1000)
    {
        for (i = 0; i < process_count; i++)
        {
            if (finished[i])
                continue;

            round++;

            need_is_zero = 1;
            for (j = 0; j < resource_count; j++)
                if (need[i][j] != 0)
                    need_is_zero = 0;

            if (need_is_zero)
            {
                finish_process(i);
                num_finished++;
                continue;
            }

            random_request(i, request);

            printf("\n--- Round %d ---\n", round);
            printf("Request <pid r0 r1 ...> : %d", i);
            for (j = 0; j < resource_count; j++)
                printf(" %d", request[j]);
            printf("\n");

            handle_request(i, request);
        }
    }

    printf("\n===== Final situation =====\n");
    print_state();

    if (num_finished == process_count)
        printf("All %d processes finished.\n", process_count);
    else
        printf("Stopped. Only %d out of %d processes finished.\n", num_finished, process_count);

    return 0;
}
