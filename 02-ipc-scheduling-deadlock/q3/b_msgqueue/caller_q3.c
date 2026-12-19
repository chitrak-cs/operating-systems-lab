// Q3(b): telephone call using a message queue. Start the receiver first.
// message type 1 = caller -> receiver, type 2 = receiver -> caller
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

    // both programs use key 1234 to get the same queue
    queue_id = msgget(1234, 0666 | IPC_CREAT);
    if (queue_id == -1)
    {
        printf("msgget didnt work\n");
        return 1;
    }

    printf("Call started. type your message and press enter. type bye to hang up\n");

    while (1)
    {
        // caller speaks
        printf("Caller: ");
        fflush(stdout);
        if (fgets(to_send.text, 100, stdin) == NULL)
            break;

        text_length = strlen(to_send.text);
        if (to_send.text[text_length - 1] == '\n')
            to_send.text[text_length - 1] = '\0';

        to_send.type = 1;
        msgsnd(queue_id, &to_send, strlen(to_send.text) + 1, 0);

        if (strcmp(to_send.text, "bye") == 0)
        {
            printf("You hung up\n");
            break;
        }

        // wait for the receiver's reply (type 2 only)
        if (msgrcv(queue_id, &received, 100, 2, 0) == -1)
        {
            printf("the call was cut\n");
            break;
        }
        printf("Receiver: %s\n", received.text);

        if (strcmp(received.text, "bye") == 0)
        {
            printf("Receiver hung up\n");
            break;
        }
    }

    return 0;
}
