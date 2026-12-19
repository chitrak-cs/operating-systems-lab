// Problem 2: LRU page replacement with two ways of finding the victim
#include <stdio.h>

#define REF_COUNT 21
#define MAX_FRAMES 6

int reference[REF_COUNT] = {9, 10, 11, 7, 12, 8, 7, 6, 12, 5,
                            4, 3, 10, 11, 12, 4, 5, 6, 9, 4, 5};


void print_header(char *title, int frame_count)
{
    int i;
    printf("\n============================================================\n");
    printf("%s - %d FRAMES\n", title, frame_count);
    printf("============================================================\n");
    printf("%-8s", "Page");
    for (i = 1; i <= frame_count; i++)
        printf("Frame%-4d", i);
    printf("%-12s%-12s\n", "Result", "Victim");
}

// one line of the table; -1 means "nothing" and is printed as "-"
void print_row(int page, int slots[], int frame_count, char *result, int victim)
{
    int i;
    printf("%-8d", page);
    for (i = 0; i < frame_count; i++)
    {
        if (slots[i] == -1)
            printf("%-9s", "-");
        else
            printf("%-9d", slots[i]);
    }
    printf("%-12s", result);
    if (victim == -1)
        printf("%-12s\n", "-");
    else
        printf("%-12d\n", victim);
}

void print_stats(int hits, int faults)
{
    printf("\nTotal page references : %d\n", REF_COUNT);
    printf("Page hits             : %d\n", hits);
    printf("Page faults           : %d\n", faults);
    printf("Hit ratio             : %.2f%%\n", hits * 100.0 / REF_COUNT);
    printf("Page fault ratio      : %.2f%%\n", faults * 100.0 / REF_COUNT);
}


// Method 1: every frame remembers when its page was last used, the oldest one is the victim
int lru_timestamp(int frame_count)
{
    int frames[MAX_FRAMES];
    int last_used[MAX_FRAMES];
    int hits = 0, faults = 0;
    int time, i;

    for (i = 0; i < frame_count; i++)
    {
        frames[i] = -1;
        last_used[i] = -1;
    }

    print_header("LRU USING COUNTER / TIMESTAMP METHOD", frame_count);

    for (time = 0; time < REF_COUNT; time++)
    {
        int page = reference[time];
        int where = -1;
        int victim = -1;
        char *result;

        for (i = 0; i < frame_count; i++)
            if (frames[i] == page)
                where = i;

        if (where != -1)
        {
            hits++;
            result = "HIT";
        }
        else
        {
            faults++;
            result = "FAULT";

            // use an empty frame if there is one
            for (i = 0; i < frame_count; i++)
                if (frames[i] == -1 && where == -1)
                    where = i;

            // otherwise replace the frame with the smallest last_used
            if (where == -1)
            {
                where = 0;
                for (i = 1; i < frame_count; i++)
                    if (last_used[i] < last_used[where])
                        where = i;
                victim = frames[where];
            }
            frames[where] = page;
        }

        last_used[where] = time;
        print_row(page, frames, frame_count, result, victim);
    }

    print_stats(hits, faults);
    return faults;
}


// Method 2: pages kept in a list, order[0] = least recently used, last = most recently used
int lru_stack(int frame_count)
{
    int order[MAX_FRAMES];
    int shown[MAX_FRAMES];
    int count = 0;
    int hits = 0, faults = 0;
    int time, i;

    print_header("LRU USING STACK / ORDERED LIST METHOD", frame_count);

    for (time = 0; time < REF_COUNT; time++)
    {
        int page = reference[time];
        int where = -1;
        int victim = -1;
        char *result;

        for (i = 0; i < count; i++)
            if (order[i] == page)
                where = i;

        if (where != -1)
        {
            hits++;
            result = "HIT";
        }
        else
        {
            faults++;
            result = "FAULT";

            // memory is full: the front page is the victim
            if (count == frame_count)
            {
                victim = order[0];
                where = 0;
            }
        }

        // remove the page from its old place (or the victim), then put it at the back
        if (where != -1)
        {
            for (i = where; i < count - 1; i++)
                order[i] = order[i + 1];
            count--;
        }
        order[count] = page;
        count++;

        for (i = 0; i < frame_count; i++)
            shown[i] = (i < count) ? order[i] : -1;
        print_row(page, shown, frame_count, result, victim);
    }

    print_stats(hits, faults);
    return faults;
}


int main()
{
    int i;
    int timestamp_faults[2], stack_faults[2];       // [0] = 5 frames, [1] = 6 frames

    printf("\nLRU PAGE REPLACEMENT ALGORITHM\n");
    printf("\nPage Reference String:\n");
    for (i = 0; i < REF_COUNT; i++)
    {
        printf("%d", reference[i]);
        if (i < REF_COUNT - 1)
            printf(", ");
    }
    printf("\n");

    timestamp_faults[0] = lru_timestamp(5);
    timestamp_faults[1] = lru_timestamp(6);
    stack_faults[0] = lru_stack(5);
    stack_faults[1] = lru_stack(6);

    printf("\n============================================================\n");
    printf("COMPARISON (page faults out of %d references)\n", REF_COUNT);
    printf("============================================================\n");
    printf("%-28s %-10s %-10s\n", "Method", "5 frames", "6 frames");
    printf("%-28s %-10d %-10d\n", "Timestamp", timestamp_faults[0], timestamp_faults[1]);
    printf("%-28s %-10d %-10d\n", "Stack", stack_faults[0], stack_faults[1]);
    if (timestamp_faults[0] == stack_faults[0] && timestamp_faults[1] == stack_faults[1])
        printf("Both methods give the same faults (they are the same algorithm).\n");
    printf("Going from 5 to 6 frames removed %d page faults.\n",
           timestamp_faults[0] - timestamp_faults[1]);

    return 0;
}
