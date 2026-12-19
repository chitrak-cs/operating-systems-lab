// Q3(b): telephone call, receiver side. Start this first, then ./caller_q3
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>

struct message
{
    long type;
    char text[100];
};

int main()
{
    int queue_id, text_length;
    struct message to_send, received;

    queue_id = msgget(1234, 0666 | IPC_CREAT);
    if (queue_id == -1)
    {
        printf("msgget didnt work\n");
        return 1;
    }

    printf("Waiting for a call...\n");

    while (1)
    {
        // wait for the caller (type 1 only)
        if (msgrcv(queue_id, &received, 100, 1, 0) == -1)
        {
            printf("the call was cut\n");
            break;
        }
        printf("Caller: %s\n", received.text);

        if (strcmp(received.text, "bye") == 0)
        {
            printf("Caller hung up\n");
            break;
        }

        // receiver replies
        printf("Receiver: ");
        fflush(stdout);
        if (fgets(to_send.text, 100, stdin) == NULL)
            break;

        text_length = strlen(to_send.text);
        if (to_send.text[text_length - 1] == '\n')
            to_send.text[text_length - 1] = '\0';

        to_send.type = 2;
        msgsnd(queue_id, &to_send, strlen(to_send.text) + 1, 0);

        if (strcmp(to_send.text, "bye") == 0)
        {
            printf("You hung up\n");
            break;
        }
    }

    // the queue stays in the system until it is removed
    msgctl(queue_id, IPC_RMID, NULL);
    return 0;
}
