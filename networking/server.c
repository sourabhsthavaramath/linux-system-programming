
/**
 * @file    server.c
 * @author  Sourabh B Sthavaramath
 * @brief   Multithreaded TCP server application.
 *
 * Creates a TCP server socket, accepts a client
 * connection and provides concurrent message
 * transmission and reception using POSIX threads.
 *
 * System Calls:
 *     socket(), bind(), listen(), accept(),
 *     read(), write(), close()
 *
 * Thread APIs:
 *     pthread_create(), pthread_join()
 *
 * Usage:
 *     ./bin/server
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

/* Connected Client Socket Descriptor */
int client_sockfd;

/**
 * @brief Thread responsible for sending messages to the client.
 * @param arg Unused thread argument.
 */
void *sender(void *arg)
{
    char buffer[BUF_SIZE];

    while (1)
    {
        printf("Enter message to client: ");
        fgets(buffer, BUF_SIZE, stdin);

        /* Transmit message through the connected socket */
        write(client_sockfd, buffer, strlen(buffer));
    }
}

/**
 * @brief Thread responsible for receiving client messages.
 * @param arg Unused thread argument.
 */
void *receiver(void *arg)
{
    char buffer[BUF_SIZE];

    while (1)
    {
        /* Receive data from the client */
        int ret = read(client_sockfd, buffer, BUF_SIZE);

        if (ret <= 0)
        {
            printf("Client disconnected\n");
            break;
        }

        /* Terminate and display the received message */
        buffer[ret] = '\0';
        printf("Client: %s", buffer);
    }
}

/**
 * @brief Initialize a TCP server and manage client communication.
 * @return Program exit status.
 */
int main()
{
    int server_sockfd;

    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;

    pthread_t t1, t2;

    /* Create TCP server socket */
    server_sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_sockfd < 0)
    {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    /* Configure server address */
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(PORT);

    /* Bind socket to the configured address and port */
    if (bind(server_sockfd, (struct sockaddr *)&server_addr,
             sizeof(server_addr)) < 0)
    {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    /* Listen for incoming client connections */
    listen(server_sockfd, 5);
    printf("Server waiting on port %d...\n", PORT);

    /* Accept an incoming client connection */
    client_len = sizeof(client_addr);

    client_sockfd = accept(server_sockfd,
                           (struct sockaddr *)&client_addr,
                           &client_len);

    if (client_sockfd < 0)
    {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    printf("Client connected\n");

    /* Create sender and receiver threads */
    pthread_create(&t1, NULL, sender, NULL);
    pthread_create(&t2, NULL, receiver, NULL);

    /* Wait for thread completion */
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    /* Release socket descriptors */
    close(client_sockfd);
    close(server_sockfd);

    return 0;
}
