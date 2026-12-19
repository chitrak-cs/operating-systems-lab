// Q2(b): same as (a), but Y starts iteration i only after X finished iteration i-1
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <sys/wait.h>

int main()
{
    int iterations, i;
    int pipe_fd[2];         // X writes a byte after each iteration, Y reads it
    char signal_byte = 'a';

    printf("Enter N (>= 10): ");
    fflush(stdout);
    scanf("%d", &iterations);

    if (iterations < 10)
    {
        printf("N should be 10 or more!\n");
        return 0;
    }

    if (pipe(pipe_fd) == -1)
    {
        printf("pipe failed\n");
        return 1;
    }

    // child X
    if (fork() == 0)
    {
        close(pipe_fd[0]);
        srand(time(NULL) + getpid());

        for (i = 1; i <= iterations; i++)
        {
            printf("X (id %d) iteration %d\n", getpid(), i);
            fflush(stdout);
            usleep(rand() % 400000);

            write(pipe_fd[1], &signal_byte, 1);     // tell Y: iteration i is done
        }
        exit(0);
    }

    // child Y
    if (fork() == 0)
    {
        close(pipe_fd[1]);
        srand(time(NULL) + getpid());

        for (i = 1; i <= iterations; i++)
        {
            // before iteration i (i > 1) wait until X finished iteration i-1
            if (i > 1)
                read(pipe_fd[0], &signal_byte, 1);

            printf("Y (id %d) iteration %d\n", getpid(), i);
            fflush(stdout);
            usleep(rand() % 400000);
        }
        exit(0);
    }

    // parent does not use the pipe
    close(pipe_fd[0]);
    close(pipe_fd[1]);

    wait(NULL);
    wait(NULL);

    printf("both X and Y are done, Y was always behind X\n");
    return 0;
}
