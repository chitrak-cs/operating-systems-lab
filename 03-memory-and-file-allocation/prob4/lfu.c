// Problem 4: LFU page replacement (4 frames) with two ways of finding the victim.
// If two pages have the same use count, the one used longer ago is removed.
#include <stdio.h>

#define REF_COUNT 21
#define FRAMES 4

int reference[REF_COUNT] = {9, 10, 11, 7, 12, 8, 7, 6, 12, 5,
                            4, 3, 10, 11, 12, 4, 5, 6, 9, 4, 5};


void print_header(char *title)
{
    int i;
    printf("\n============================================================\n");
    printf("%s (%d FRAMES)\n", title, FRAMES);
    printf("============================================================\n");
    printf("%-8s", "Page");
    for (i = 1; i <= FRAMES; i++)
        printf("Frame%-4d", i);
    printf("%-12s%-12s\n", "Result", "Victim");
}

// one line of the table; -1 means "nothing" and is printed as "-"
void print_row(int page, int slots[], char *result, int victim)
{
    int i;
    printf("%-8d", page);
    for (i = 0; i < FRAMES; i++)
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


// Method 1: a use count for every frame, search all frames for the smallest count
int lfu_counter()
{
    int frames[FRAMES];
    int use_count[FRAMES];
    int last_used[FRAMES];
    int hits = 0, faults = 0;
    int time, i;

    for (i = 0; i < FRAMES; i++)
    {
        frames[i] = -1;
        use_count[i] = 0;
        last_used[i] = -1;
    }

    print_header("LFU USING FREQUENCY COUNTER + LINEAR SEARCH");

    for (time = 0; time < REF_COUNT; time++)
    {
        int page = reference[time];
        int where = -1;
        int victim = -1;
        char *result;

        for (i = 0; i < FRAMES; i++)
            if (frames[i] == page)
                where = i;

        if (where != -1)
        {
            hits++;
            use_count[where]++;
            result = "HIT";
        }
        else
        {
            faults++;
            result = "FAULT";

            // use an empty frame if there is one
            for (i = 0; i < FRAMES; i++)
                if (frames[i] == -1 && where == -1)
                    where = i;

            // otherwise find the smallest count (older page wins a tie)
            if (where == -1)
            {
                where = 0;
                for (i = 1; i < FRAMES; i++)
                {
                    if (use_count[i] < use_count[where])
                        where = i;
                    else if (use_count[i] == use_count[where] && last_used[i] < last_used[where])
                        where = i;
                }
                victim = frames[where];
            }

            frames[where] = page;
            use_count[where] = 1;
        }

        last_used[where] = time;
        print_row(page, frames, result, victim);
    }

    print_stats(hits, faults);
    return faults;
}


// Method 2: pages kept in a list sorted by (use count, last used), the first one is the victim
struct Entry
{
    int page;
    int use_count;
    int last_used;
};

// bubble sort: the page that should be removed first goes to the front
void sort_list(struct Entry list[], int count)
{
    int i, j;
    struct Entry temp;

    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - 1 - i; j++)
        {
            if (list[j].use_count > list[j + 1].use_count ||
                (list[j].use_count == list[j + 1].use_count && list[j].last_used > list[j + 1].last_used))
            {
                temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
}

int lfu_ordered_list()
{
    struct Entry list[FRAMES];
    int shown[FRAMES];
    int count = 0;
    int hits = 0, faults = 0;
    int time, i;

    print_header("LFU USING FREQUENCY-ORDERED LIST");

    for (time = 0; time < REF_COUNT; time++)
    {
        int page = reference[time];
        int where = -1;
        int victim = -1;
        char *result;

        for (i = 0; i < count; i++)
            if (list[i].page == page)
                where = i;

        if (where != -1)
        {
            hits++;
            list[where].use_count++;
            list[where].last_used = time;
            result = "HIT";
        }
        else
        {
            faults++;
            result = "FAULT";

            // list is full: remove the first page
            if (count == FRAMES)
            {
                victim = list[0].page;
                for (i = 0; i < count - 1; i++)
                    list[i] = list[i + 1];
                count--;
            }

            list[count].page = page;
            list[count].use_count = 1;
            list[count].last_used = time;
            count++;
        }

        sort_list(list, count);

        for (i = 0; i < FRAMES; i++)
            shown[i] = (i < count) ? list[i].page : -1;
        print_row(page, shown, result, victim);
    }

    print_stats(hits, faults);
    return faults;
}


int main()
{
    int i, faults_1, faults_2;

    printf("\nLEAST FREQUENTLY USED (LFU) PAGE REPLACEMENT\n");
    printf("\nPage Reference String:\n");
    for (i = 0; i < REF_COUNT; i++)
    {
        printf("%d", reference[i]);
        if (i < REF_COUNT - 1)
            printf(", ");
    }
    printf("\n");

    faults_1 = lfu_counter();
    faults_2 = lfu_ordered_list();

    printf("\n============================================================\n");
    printf("COMPARISON: counter method -> %d faults, ordered list method -> %d faults\n", faults_1, faults_2);
    printf("============================================================\n");

    return 0;
}
