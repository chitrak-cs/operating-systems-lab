// Problem 6: linked file allocation simulator
// Every block stores the number of the next block of the file (-1 = NULL, the end).
#include <stdio.h>
#include <string.h>

#define DISK_SIZE 50
#define MAX_FILES 20
#define NAME_LENGTH 30

struct File
{
    char name[NAME_LENGTH];
    int start_block;
    int end_block;
    int block_count;
    int in_use;
};

int disk_used[DISK_SIZE];       // 0 = free, 1 = used
int next_block[DISK_SIZE];      // pointer stored in every block
struct File files[MAX_FILES];


void start_disk()
{
    int i;
    for (i = 0; i < DISK_SIZE; i++)
    {
        disk_used[i] = 0;
        next_block[i] = -1;
    }
    for (i = 0; i < MAX_FILES; i++)
        files[i].in_use = 0;
}

// lowest free block, or -1 if the disk is full
int find_free_block()
{
    int i;
    for (i = 0; i < DISK_SIZE; i++)
        if (disk_used[i] == 0)
            return i;
    return -1;
}

// number of the file with this name, or -1
int find_file(char *name)
{
    int i;
    for (i = 0; i < MAX_FILES; i++)
        if (files[i].in_use && strcmp(files[i].name, name) == 0)
            return i;
    return -1;
}

// prints a chain like  3 -> 4 -> 7 -> NULL  by following the pointers
void print_chain(int start_block)
{
    int block = start_block;
    while (block != -1)
    {
        printf("%d", block);
        block = next_block[block];
        if (block != -1)
            printf(" -> ");
    }
    printf(" -> NULL\n");
}


void create_file()
{
    char name[NAME_LENGTH];
    int blocks_needed, free_blocks = 0;
    int entry = -1;
    int i, block;

    printf("\nEnter file name: ");
    if (scanf("%29s", name) != 1)
    {
        printf("Invalid file name.\n");
        return;
    }
    if (find_file(name) != -1)
    {
        printf("A file with this name already exists.\n");
        return;
    }

    printf("Enter number of data blocks required: ");
    if (scanf("%d", &blocks_needed) != 1 || blocks_needed <= 0 || blocks_needed > DISK_SIZE)
    {
        printf("Invalid number of blocks.\n");
        return;
    }

    // find an empty place in the file table
    for (i = 0; i < MAX_FILES; i++)
        if (files[i].in_use == 0 && entry == -1)
            entry = i;
    if (entry == -1)
    {
        printf("File table is full.\n");
        return;
    }

    for (i = 0; i < DISK_SIZE; i++)
        if (disk_used[i] == 0)
            free_blocks++;
    if (free_blocks < blocks_needed)
    {
        printf("Not enough free disk blocks.\n");
        printf("Required: %d\n", blocks_needed);
        printf("Available: %d\n", free_blocks);
        return;
    }

    strcpy(files[entry].name, name);
    files[entry].start_block = -1;
    files[entry].block_count = 0;
    files[entry].in_use = 1;

    // take free blocks one by one and link each to the previous one
    for (i = 0; i < blocks_needed; i++)
    {
        block = find_free_block();
        disk_used[block] = 1;
        next_block[block] = -1;

        if (files[entry].start_block == -1)
            files[entry].start_block = block;
        else
            next_block[files[entry].end_block] = block;

        files[entry].end_block = block;
        files[entry].block_count++;
    }

    printf("\nFile '%s' allocated successfully.\n", name);
    printf("Start block: %d\n", files[entry].start_block);
    printf("End block: %d\n", files[entry].end_block);
    printf("Block chain: ");
    print_chain(files[entry].start_block);
}


void show_file_table()
{
    int any_file = 0;
    int i;

    printf("\n================ LINKED FILE ALLOCATION TABLE ================\n");
    printf("%-18s %-12s %-12s %-12s %s\n", "File Name", "Start", "End", "Blocks", "Block Chain");
    printf("--------------------------------------------------------------------------\n");

    for (i = 0; i < MAX_FILES; i++)
    {
        if (files[i].in_use == 0)
            continue;

        any_file = 1;
        printf("%-18s %-12d %-12d %-12d ", files[i].name, files[i].start_block,
               files[i].end_block, files[i].block_count);
        print_chain(files[i].start_block);
    }

    if (any_file == 0)
        printf("No files have been allocated yet.\n");
    printf("--------------------------------------------------------------------------\n");
}


void show_disk_status()
{
    int used_blocks = 0;
    int i;

    printf("\n======================= DISK BLOCK STATUS =======================\n");
    for (i = 0; i < DISK_SIZE; i++)
    {
        if (disk_used[i] == 0)
        {
            printf("Block %2d: FREE\n", i);
            continue;
        }

        printf("Block %2d: OCCUPIED, next block = ", i);
        if (next_block[i] == -1)
            printf("NULL\n");
        else
            printf("%d\n", next_block[i]);
        used_blocks++;
    }

    printf("-----------------------------------------------------------------\n");
    printf("Total blocks    : %d\n", DISK_SIZE);
    printf("Occupied blocks : %d\n", used_blocks);
    printf("Free blocks     : %d\n", DISK_SIZE - used_blocks);
    printf("-----------------------------------------------------------------\n");
}


void delete_file()
{
    char name[NAME_LENGTH];
    int entry, block, following;

    printf("\nEnter file name to delete: ");
    if (scanf("%29s", name) != 1)
    {
        printf("Invalid file name.\n");
        return;
    }

    entry = find_file(name);
    if (entry == -1)
    {
        printf("File '%s' not found.\n", name);
        return;
    }

    // walk along the chain and free every block
    block = files[entry].start_block;
    while (block != -1)
    {
        following = next_block[block];      // remember it before clearing this block
        disk_used[block] = 0;
        next_block[block] = -1;
        block = following;
    }
    files[entry].in_use = 0;

    printf("File '%s' deleted successfully.\n", name);
    printf("All blocks in its linked chain are now free.\n");
}


int main()
{
    int choice;

    start_disk();

    printf("=============================================\n");
    printf("        LINKED FILE ALLOCATION SIMULATOR\n");
    printf("=============================================\n");
    printf("Disk size: %d blocks (0 to %d)\n", DISK_SIZE, DISK_SIZE - 1);

    do
    {
        printf("\n--------------- MENU ---------------\n");
        printf("1. Create / Allocate a file\n");
        printf("2. Display file allocation table\n");
        printf("3. Display disk block status\n");
        printf("4. Delete a file\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Exiting.\n");
            break;
        }

        if (choice == 1)
            create_file();
        else if (choice == 2)
            show_file_table();
        else if (choice == 3)
            show_disk_status();
        else if (choice == 4)
            delete_file();
        else if (choice == 5)
            printf("Exiting linked file allocation simulator.\n");
        else
            printf("Invalid choice. Please enter 1 to 5.\n");

    } while (choice != 5);

    return 0;
}
