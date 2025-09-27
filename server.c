#define _XOPEN_SOURCE
#define _POSIX_C_SOURCE 200809L
#define MAX_MSG_SIZE 4096
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h> 
#include <stdbool.h>

volatile sig_atomic_t keep_running = 1; 

#define PORT 8080

// void handle_client(int client_sock)
// {
//     char buffer[1024];
//     read(client_sock, buffer, sizeof(buffer));
//     printf("Received: %s\n", buffer);
//     write(client_sock, "Hello from server", 17);
//     close(client_sock);
// }

void handle_client(int client_sock)
{
    char buffer[MAX_MSG_SIZE];
    int total_bytes_read = 0;
    int bytes_received;

    
    do {
       
        bytes_received = read(client_sock, buffer + total_bytes_read, 
                              MAX_MSG_SIZE - total_bytes_read);

        if (bytes_received > 0) {
            total_bytes_read += bytes_received;
        }
    } while (bytes_received > 0 && total_bytes_read < MAX_MSG_SIZE);
    
   
    if (total_bytes_read < MAX_MSG_SIZE) {
        buffer[total_bytes_read] = '\0';
    } else {
        buffer[MAX_MSG_SIZE - 1] = '\0';
    }

   if (strstr(buffer, "shutdown") != NULL) {
        printf("Received shutdown command. Signaling parent...\n");
        kill(getppid(), SIGINT); 
    } else {
        printf("Received %d bytes: %s\n", total_bytes_read, buffer);
    }

    write(client_sock, "Hello from server", 17);
    close(client_sock);
}

void sigchld_handler(int s)
{
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

void sigint_handler(int s)
{
    keep_running = 0;
}

int main()
{
    int server_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;

    server_sock = socket(AF_INET, SOCK_STREAM, 0);

    int opt = 1;
    if (setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
    {
        perror("setsockopt SO_REUSEADDR failed");
        exit(EXIT_FAILURE);
    }



    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    bind(server_sock, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_sock, 5);

    // struct sigaction sa;
    // sa.sa_handler = sigchld_handler;
    // sigemptyset(&sa.sa_mask);
    // sa.sa_flags = SA_RESTART;       
    
    // if (sigaction(SIGCHLD, &sa, NULL) == -1) {
    //     perror("sigaction");
    //     exit(1);
    // }
    
    struct sigaction sa_int;
    sa_int.sa_handler = sigint_handler;
    sigemptyset(&sa_int.sa_mask);
    sa_int.sa_flags = 0;
    if (sigaction(SIGINT, &sa_int, NULL) == -1) {
        perror("sigaction SIGINT");
        exit(1);
    }

    while (keep_running) {
        addr_size = sizeof(client_addr);
        client_sock = accept(server_sock, (struct sockaddr*)&client_addr,
                             &addr_size);

        if (fork() == 0) {
            handle_client(client_sock);
            exit(0);
        }
    }
    printf("\nGraceful shutdown initiated. Closing listening socket...\n");
    close(server_sock);
    return 0;
}