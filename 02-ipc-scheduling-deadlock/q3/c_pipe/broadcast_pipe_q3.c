// Q3(c): one broadcaster, several listeners who may talk back, using pipes.
// Each listener has two pipes: one down (broadcaster -> listener), one up (listener -> broadcaster).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>
#include <sys/wait.h>

#define LISTENERS 3
#define SIZE 100        // every message is exactly 100 bytes
#define ROUNDS 6

int main()
{
    int to_listener[LISTENERS][2];
    int from_listener[LISTENERS][2];
    char message[SIZE];
    char reply[SIZE];
    int i, j, round, heard;

    for (i = 0; i < LISTENERS; i++)
    {
        pipe(to_listener[i]);
        pipe(from_listener[i]);
    }

    // create the listener processes
    for (i = 0; i < LISTENERS; i++)
    {
        if (fork() == 0)
        {
            // close the pipe ends this listener does not use
            // (an open write end would stop read() from ever reaching end of file)
            for (j = 0; j < LISTENERS; j++)
            {
                close(to_listener[j][1]);
                close(from_listener[j][0]);
                if (j != i)
                {
                    close(to_listener[j][0]);
                    close(from_listener[j][1]);
                }
            }

            srand(time(NULL) + getpid());
            round = 0;

            // read broadcasts until the broadcaster closes the pipe
            while (read(to_listener[i][0], message, SIZE) > 0)
            {
                round++;
                printf("   Listener %d got: %s\n", i + 1, message);
                fflush(stdout);

                // talk back about half of the time
                if (rand() % 2 == 0)
                {
                    memset(reply, 0, SIZE);
                    sprintf(reply, "Listener %d says thanks for round %d", i + 1, round);
                    write(from_listener[i][1], reply, SIZE);
                }
            }
            exit(0);
        }
    }

    // broadcaster: close unused ends; reading replies must not block
    for (i = 0; i < LISTENERS; i++)
    {
        close(to_listener[i][0]);
        close(from_listener[i][1]);
        fcntl(from_listener[i][0], F_SETFL, O_NONBLOCK);
    }

    for (round = 1; round <= ROUNDS; round++)
    {
        memset(message, 0, SIZE);
        sprintf(message, "Weather broadcast number %d", round);

        for (i = 0; i < LISTENERS; i++)
            write(to_listener[i][1], message, SIZE);
        printf("Broadcaster sent round %d\n", round);

        sleep(1);   // give the listeners time to reply

        // collect the replies (read gives -1 at once when a pipe is empty)
        heard = 0;
        for (i = 0; i < LISTENERS; i++)
        {
            while (read(from_listener[i][0], reply, SIZE) > 0)
            {
                printf("Broadcaster heard: %s\n", reply);
                heard++;
            }
        }
        if (heard == 0)
            printf("Broadcaster heard nothing this round\n");
    }

    // closing the pipes ends the listeners' read loops
    for (i = 0; i < LISTENERS; i++)
        close(to_listener[i][1]);
    for (i = 0; i < LISTENERS; i++)
        wait(NULL);

    printf("done\n");
    return 0;
}
