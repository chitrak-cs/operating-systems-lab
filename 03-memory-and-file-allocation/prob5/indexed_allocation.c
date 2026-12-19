// Problem 5: indexed file allocation simulator
// Every file has one index block that stores the block numbers of its data blocks.
#include <stdio.h>
#include <string.h>

#define DISK_SIZE 50
#define MAX_FILES 20
#define MAX_FILE_BLOCKS 50
#define NAME_LENGTH 30

struct File
{
    char name[NAME_LENGTH];
    int index_block;
    int data_blocks[MAX_FILE_BLOCKS];
    int block_count;
    int in_use;
};

int disk[DISK_SIZE];            // 0 = free, 1 = used
struct File files[MAX_FILES];


void start_disk()
{
    int i;
    for (i = 0; i < DISK_SIZE; i++)
        disk[i] = 0;
    for (i = 0; i < MAX_FILES; i++)
        files[i].in_use = 0;
}

// lowest free block, or -1 if the disk is full
int find_free_block()
{
    int i;
    for (i = 0; i < DISK_SIZE; i++)
        if (disk[i] == 0)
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


void create_file()
{
    char name[NAME_LENGTH];
    int blocks_needed, free_blocks = 0;
    int entry = -1;
    int i;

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
    if (scanf("%d", &blocks_needed) != 1 || blocks_needed <= 0 || blocks_needed > MAX_FILE_BLOCKS)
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

    // the data blocks and one extra index block must be free
    for (i = 0; i < DISK_SIZE; i++)
        if (disk[i] == 0)
            free_blocks++;
    if (free_blocks < blocks_needed + 1)
    {
        printf("Not enough free disk blocks.\n");
        printf("Required: %d blocks\n", blocks_needed + 1);
        printf("Available: %d blocks\n", free_blocks);
        return;
    }

    // index block first, then the data blocks
    files[entry].index_block = find_free_block();
    disk[files[entry].index_block] = 1;

    for (i = 0; i < blocks_needed; i++)
    {
        files[entry].data_blocks[i] = find_free_block();
        disk[files[entry].data_blocks[i]] = 1;
    }

    strcpy(files[entry].name, name);
    files[entry].block_count = blocks_needed;
    files[entry].in_use = 1;

    printf("\nFile '%s' allocated successfully.\n", name);
    printf("Index block: %d\n", files[entry].index_block);
    printf("Data blocks: ");
    for (i = 0; i < blocks_needed; i++)
    {
        printf("%d", files[entry].data_blocks[i]);
        if (i < blocks_needed - 1)
            printf(" -> ");
    }
    printf("\n");
}


void show_file_table()
{
    int any_file = 0;
    int i, j;

    printf("\n================ INDEXED FILE ALLOCATION TABLE ================\n");
    printf("%-18s %-15s %s\n", "File Name", "Index Block", "Data Blocks");
    printf("----------------------------------------------------------------\n");

    for (i = 0; i < MAX_FILES; i++)
    {
        if (files[i].in_use == 0)
            continue;

        any_file = 1;
        printf("%-18s %-15d ", files[i].name, files[i].index_block);
        for (j = 0; j < files[i].block_count; j++)
        {
            printf("%d", files[i].data_blocks[j]);
            if (j < files[i].block_count - 1)
                printf(", ");
        }
        printf("\n");
    }

    if (any_file == 0)
        printf("No files have been allocated yet.\n");
    printf("----------------------------------------------------------------\n");
}


void show_disk_status()
{
    int used_blocks = 0;
    int i;

    printf("\n====================== DISK BLOCK STATUS ======================\n");
    for (i = 0; i < DISK_SIZE; i++)
    {
        if (disk[i] == 1)
        {
            printf("Block %2d: OCCUPIED\n", i);
            used_blocks++;
        }
        else
            printf("Block %2d: FREE\n", i);
    }

    printf("----------------------------------------------------------------\n");
    printf("Total blocks    : %d\n", DISK_SIZE);
    printf("Occupied blocks : %d\n", used_blocks);
    printf("Free blocks     : %d\n", DISK_SIZE - used_blocks);
    printf("----------------------------------------------------------------\n");
}


void delete_file()
{
    char name[NAME_LENGTH];
    int entry, i;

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

    // free the index block and every data block
    disk[files[entry].index_block] = 0;
    for (i = 0; i < files[entry].block_count; i++)
        disk[files[entry].data_blocks[i]] = 0;
    files[entry].in_use = 0;

    printf("File '%s' deleted successfully.\n", name);
    printf("Its index block and data blocks are now free.\n");
}


int main()
{
    int choice;

    start_disk();

    printf("=============================================\n");
    printf("       INDEXED FILE ALLOCATION SIMULATOR\n");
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
            printf("Exiting indexed file allocation simulator.\n");
        else
            printf("Invalid choice. Please enter 1 to 5.\n");

    } while (choice != 5);

    return 0;
}
