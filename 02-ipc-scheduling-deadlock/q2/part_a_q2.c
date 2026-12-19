// Q2(a): two children X and Y, each doing N iterations with random sleeps
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <sys/wait.h>

// the child prints its name and iteration number, then sleeps a random time
void run_child(char name, int iterations, int max_sleep)
{
    int i;

    srand(time(NULL) + getpid());   // different random numbers for each child

    for (i = 1; i <= iterations; i++)
    {
        printf("%c (id %d) iteration %d\n", name, getpid(), i);
        fflush(stdout);
        usleep(rand() % max_sleep);     // microseconds
    }
    exit(0);
}

int main()
{
    int iterations;

    // change these to get a different interleaving of X and Y
    int x_max_sleep = 300000;       // X sleeps up to 0.3 sec
    int y_max_sleep = 600000;       // Y sleeps up to 0.6 sec

    printf("Enter N (>= 10): ");
    fflush(stdout);
    scanf("%d", &iterations);

    if (iterations < 10)
    {
        printf("N should be 10 or more!\n");
        return 0;
    }

    if (fork() == 0)
        run_child('X', iterations, x_max_sleep);

    if (fork() == 0)
        run_child('Y', iterations, y_max_sleep);

    // parent waits for both children
    wait(NULL);
    wait(NULL);

    printf("both X and Y are done, %d iterations each\n", iterations);
    return 0;
}
