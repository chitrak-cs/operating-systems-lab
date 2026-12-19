// Problem 1: first fit, best fit and worst fit memory allocation
#include <stdio.h>
#include <string.h>

#define MAX_BLOCKS 32

#define FIRST_FIT 0
#define BEST_FIT 1
#define WORST_FIT 2

// one block of memory: either a process or a hole
struct Block
{
    int start;
    int size;
    int is_hole;
    char name[8];       // "P0", "P1", ... or "HOLE"
};

struct Process
{
    char name[8];
    int size;
};


// P0 to P3 are already in memory, with holes between them (addresses 0001 to 9999)
void start_memory(struct Block memory[], int *block_count)
{
    struct Block first_state[] = {
        {1,    99,   1, "HOLE"},
        {100,  800,  0, "P0"},
        {900,  310,  1, "HOLE"},
        {1210, 300,  0, "P1"},
        {1510, 360,  1, "HOLE"},
        {1870, 550,  0, "P2"},
        {2420, 100,  1, "HOLE"},
        {2520, 700,  0, "P3"},
        {3220, 6780, 1, "HOLE"}
    };
    int i;

    *block_count = sizeof(first_state) / sizeof(first_state[0]);
    for (i = 0; i < *block_count; i++)
        memory[i] = first_state[i];
}


void print_memory(struct Block memory[], int block_count, char *title)
{
    int i;

    printf("\n%s\n", title);
    printf("---------------------------------------------------------------\n");
    printf("%-10s %-12s %-12s %-12s\n", "Block", "Start", "End", "Size(bytes)");
    printf("---------------------------------------------------------------\n");

    for (i = 0; i < block_count; i++)
    {
        printf("%-10s %04d         %04d         %-12d\n", memory[i].name,
               memory[i].start, memory[i].start + memory[i].size - 1, memory[i].size);
    }
    printf("---------------------------------------------------------------\n");
}


// puts the process in a hole chosen by the strategy; returns 0 if no hole is big enough
int put_process(struct Block memory[], int *block_count, struct Process proc, int strategy)
{
    int i, chosen = -1;

    // look at every hole that is big enough and keep the best one
    for (i = 0; i < *block_count; i++)
    {
        if (memory[i].is_hole == 0 || memory[i].size < proc.size)
            continue;

        if (chosen == -1)
            chosen = i;
        else if (strategy == BEST_FIT && memory[i].size < memory[chosen].size)
            chosen = i;
        else if (strategy == WORST_FIT && memory[i].size > memory[chosen].size)
            chosen = i;

        if (strategy == FIRST_FIT)
            break;
    }

    if (chosen == -1)
        return 0;

    int hole_start = memory[chosen].start;
    int left_over = memory[chosen].size - proc.size;

    // the process takes the start of the hole
    memory[chosen].size = proc.size;
    memory[chosen].is_hole = 0;
    strcpy(memory[chosen].name, proc.name);

    // what is left of the hole becomes a new hole right after the process
    if (left_over > 0)
    {
        for (i = *block_count; i > chosen + 1; i--)
            memory[i] = memory[i - 1];

        memory[chosen + 1].start = hole_start + proc.size;
        memory[chosen + 1].size = left_over;
        memory[chosen + 1].is_hole = 1;
        strcpy(memory[chosen + 1].name, "HOLE");
        (*block_count)++;
    }

    return 1;
}


int main()
{
    // the four arrival orders of P4, P5 and P6
    struct Process orders[4][3] = {
        {{"P4", 350}, {"P5", 500}, {"P6", 150}},
        {{"P6", 150}, {"P5", 500}, {"P4", 350}},
        {{"P5", 500}, {"P4", 350}, {"P6", 150}},
        {{"P6", 150}, {"P4", 350}, {"P5", 500}}
    };
    char *order_names[4] = {"(a) P4 -> P5 -> P6", "(b) P6 -> P5 -> P4",
                            "(c) P5 -> P4 -> P6", "(d) P6 -> P4 -> P5"};
    char *strategy_names[3] = {"FIRST FIT", "BEST FIT", "WORST FIT"};

    struct Block memory[MAX_BLOCKS];
    int block_count;
    char title[100];
    int strategy, o, k;

    for (strategy = FIRST_FIT; strategy <= WORST_FIT; strategy++)
    {
        printf("\n\n============================================================\n");
        printf("                    %s ALLOCATION\n", strategy_names[strategy]);
        printf("============================================================\n");

        for (o = 0; o < 4; o++)
        {
            // every order starts again from the same initial memory
            start_memory(memory, &block_count);

            printf("\n\n******** SEQUENCE %s ********\n", order_names[o]);
            print_memory(memory, block_count, "Initial memory map (P0 to P3)");

            // bring the processes one by one and show the map after each
            for (k = 0; k < 3; k++)
            {
                struct Process proc = orders[o][k];

                if (put_process(memory, &block_count, proc, strategy))
                    sprintf(title, "After %s (%d bytes) is accommodated", proc.name, proc.size);
                else
                    sprintf(title, "%s (%d bytes) could NOT be accommodated", proc.name, proc.size);

                print_memory(memory, block_count, title);
            }
        }
    }

    return 0;
}
