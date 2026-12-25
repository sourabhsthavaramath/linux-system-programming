
/**
 * @file    client.c
 * @author  Sourabh B Sthavaramath
 * @brief   Multithreaded TCP client application.
 *
 * Establishes a TCP connection with a server and
 * provides concurrent message transmission and
 * reception using POSIX threads.
 *
 * System Calls:
 *     socket(), connect(), read(), write(), close()
 *
 * Thread APIs:
 *     pthread_create(), pthread_join()
 *
 * Usage:
 *     ./bin/client
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <pthread.h>

/* Network Configuration */
#define PORT      9734
#define BUF_SIZE  100

/* Global Socket Descriptor */
int sockfd;

/**
 * @brief Thread responsible for sending messages to the server.
 * @param arg Unused thread argument.
 */
void *sender(void *arg)
{
    char buffer[BUF_SIZE];

    while (1)
    {
        printf("Enter message to server: ");
        fgets(buffer, BUF_SIZE, stdin);

        /* Transmit message through the TCP socket */
        write(sockfd, buffer, strlen(buffer));
    }
}

/**
 * @brief Thread responsible for receiving server messages.
 * @param arg Unused thread argument.
 */
void *receiver(void *arg)
{
    char buffer[BUF_SIZE];

    while (1)
    {
        /* Receive data from the server */
        int ret = read(sockfd, buffer, BUF_SIZE);

        if (ret <= 0)
        {
            printf("Server disconnected\n");
            break;
        }

        /* Terminate and display the received message */
        buffer[ret] = '\0';
        printf("Server: %s", buffer);
    }
}

/**
 * @brief Establish a TCP connection and create communication threads.
 * @return Program exit status.
 */
int main()
{
    struct sockaddr_in server_addr;
    pthread_t t1, t2;

    /* Create TCP socket */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    /* Configure server address */
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(PORT);

    /* Establish connection with the server */
    if (connect(sockfd, (struct sockaddr *)&server_addr,
                sizeof(server_addr)) < 0)
    {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    printf("Connected to server\n");

    /* Create sender and receiver threads */
    pthread_create(&t1, NULL, sender, NULL);
    pthread_create(&t2, NULL, receiver, NULL);

    /* Wait for thread completion */
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    /* Release socket descriptor */
    close(sockfd);

    return 0;
}
