// Q3(a): weather broadcaster using FIFOs (one FIFO per listener). Start the listeners first.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>

#define LISTENERS 3
#define UPDATES 5

int main()
{
    int fifo_fd[LISTENERS];
    char fifo_name[50];
    char message[100];
    int i, j, temperature, humidity;
    char *weather[] = {"Sunny", "Cloudy", "Rainy", "Windy", "Stormy"};

    srand(time(NULL));

    // create weather_fifo_1, weather_fifo_2, ...
    for (i = 0; i < LISTENERS; i++)
    {
        sprintf(fifo_name, "weather_fifo_%d", i + 1);
        mkfifo(fifo_name, 0666);
    }

    // opening for writing waits until the listener opens its side
    for (i = 0; i < LISTENERS; i++)
    {
        sprintf(fifo_name, "weather_fifo_%d", i + 1);
        printf("waiting for listener %d...\n", i + 1);

        fifo_fd[i] = open(fifo_name, O_WRONLY);
        if (fifo_fd[i] == -1)
        {
            printf("could not open %s\n", fifo_name);
            return 1;
        }
        printf("listener %d connected\n", i + 1);
    }

    // send each update to every listener
    for (i = 1; i <= UPDATES; i++)
    {
        temperature = 15 + rand() % 20;
        humidity = 30 + rand() % 60;
        sprintf(message, "Update %d: %d C, humidity %d%%, %s\n",
                i, temperature, humidity, weather[rand() % 5]);

        for (j = 0; j < LISTENERS; j++)
            write(fifo_fd[j], message, strlen(message));

        printf("sent: %s", message);
        sleep(2);
    }

    // closing tells the listeners the broadcast is over, then delete the FIFO files
    for (i = 0; i < LISTENERS; i++)
    {
        close(fifo_fd[i]);
        sprintf(fifo_name, "weather_fifo_%d", i + 1);
        unlink(fifo_name);
    }

    printf("broadcast finished\n");
    return 0;
}
