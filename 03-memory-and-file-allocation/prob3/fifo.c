// Problem 3: FIFO page replacement with 4 and 7 frames
#include <stdio.h>

#define REF_COUNT 21
#define MAX_FRAMES 7

int reference[REF_COUNT] = {9, 10, 11, 7, 12, 8, 7, 6, 12, 5,
                            4, 3, 10, 11, 12, 4, 5, 6, 9, 4, 5};


int fifo(int frame_count)
{
    int frames[MAX_FRAMES];
    int next_frame = 0;         // frame holding the oldest page (or the next empty one)
    int hits = 0, faults = 0;
    int i, j;

    for (i = 0; i < frame_count; i++)
        frames[i] = -1;

    printf("\n============================================================\n");
    printf("FIFO PAGE REPLACEMENT - %d FRAMES\n", frame_count);
    printf("============================================================\n");
    printf("%-8s", "Page");
    for (i = 1; i <= frame_count; i++)
        printf("Frame%-4d", i);
    printf("%-12s%-12s\n", "Result", "Victim");

    for (i = 0; i < REF_COUNT; i++)
    {
        int page = reference[i];
        int found = 0;
        int victim = -1;
        char *result;

        for (j = 0; j < frame_count; j++)
            if (frames[j] == page)
                found = 1;

        if (found)
        {
            hits++;
            result = "HIT";
        }
        else
        {
            // the new page replaces the oldest one, then the pointer moves on in a circle
            faults++;
            result = "FAULT";
            victim = frames[next_frame];
            frames[next_frame] = page;
            next_frame = (next_frame + 1) % frame_count;
        }

        printf("%-8d", page);
        for (j = 0; j < frame_count; j++)
        {
            if (frames[j] == -1)
                printf("%-9s", "-");
            else
                printf("%-9d", frames[j]);
        }
        printf("%-12s", result);
        if (victim == -1)
            printf("%-12s\n", "-");
        else
            printf("%-12d\n", victim);
    }

    printf("\nTotal page references : %d\n", REF_COUNT);
    printf("Page hits             : %d\n", hits);
    printf("Page faults           : %d\n", faults);
    printf("Hit ratio             : %.2f%%\n", hits * 100.0 / REF_COUNT);
    printf("Page fault ratio      : %.2f%%\n", faults * 100.0 / REF_COUNT);

    return faults;
}


int main()
{
    int i, faults_with_4, faults_with_7;

    printf("\nFIRST IN FIRST OUT (FIFO) PAGE REPLACEMENT\n");
    printf("\nPage Reference String:\n");
    for (i = 0; i < REF_COUNT; i++)
    {
        printf("%d", reference[i]);
        if (i < REF_COUNT - 1)
            printf(", ");
    }
    printf("\n");

    faults_with_4 = fifo(4);
    faults_with_7 = fifo(7);

    printf("\n============================================================\n");
    printf("COMPARISON: 4 frames -> %d faults,  7 frames -> %d faults\n", faults_with_4, faults_with_7);
    printf("============================================================\n");

    return 0;
}
