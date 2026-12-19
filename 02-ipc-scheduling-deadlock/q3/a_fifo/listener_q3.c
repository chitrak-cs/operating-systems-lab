// Q3(a): weather listener. Usage: ./listener_q3 <id>   (id = 1, 2 or 3)
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{
    char fifo_name[50];
    char buffer[100];
    int fifo_fd, bytes_read, id;

    if (argc < 2)
    {
        printf("usage: ./listener_q3 <id>     (id is 1, 2 or 3)\n");
        return 0;
    }

    id = atoi(argv[1]);
    sprintf(fifo_name, "weather_fifo_%d", id);
    mkfifo(fifo_name, 0666);        // in case we started before the broadcaster

    printf("listener %d waiting for the broadcaster...\n", id);
    fifo_fd = open(fifo_name, O_RDONLY);
    if (fifo_fd == -1)
    {
        printf("could not open %s\n", fifo_name);
        return 1;
    }
    printf("listener %d connected\n", id);

    // read() returns 0 when the broadcaster closes the FIFO
    while ((bytes_read = read(fifo_fd, buffer, 99)) > 0)
    {
        buffer[bytes_read] = '\0';
        printf("listener %d got -> %s", id, buffer);
    }

    printf("listener %d: broadcast is over\n", id);
    close(fifo_fd);
    return 0;
}
