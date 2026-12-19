// Q1: X and Y share x and y using two pipes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    int x_to_y[2];      // X writes x, Y reads it
    int y_to_x[2];      // Y writes y, X reads it
    int x, y;
    int child_pid;

    setbuf(stdout, NULL);   // print immediately so the order is easy to follow

    if (pipe(x_to_y) == -1 || pipe(y_to_x) == -1)
    {
        printf("pipe failed\n");
        exit(1);
    }

    child_pid = fork();
    if (child_pid < 0)
    {
        printf("fork failed\n");
        exit(1);
    }

    if (child_pid == 0)
    {
        // child = Y: writes y first, then waits for x
        close(x_to_y[1]);
        close(y_to_x[0]);

        y = 200;
        printf("Y: writing y = %d\n", y);
        write(y_to_x[1], &y, sizeof(y));

        printf("Y: waiting to read x\n");
        read(x_to_y[0], &x, sizeof(x));     // blocks until X has written x
        printf("Y: got x = %d\n", x);
    }
    else
    {
        // parent = X: works for 2 seconds, writes x, then reads y
        close(x_to_y[0]);
        close(y_to_x[1]);

        x = 100;
        printf("X: doing some work first\n");
        sleep(2);

        printf("X: writing x = %d\n", x);
        write(x_to_y[1], &x, sizeof(x));

        printf("X: waiting to read y\n");
        read(y_to_x[0], &y, sizeof(y));     // blocks until Y has written y
        printf("X: got y = %d\n", y);

        wait(NULL);
    }

    return 0;
}
