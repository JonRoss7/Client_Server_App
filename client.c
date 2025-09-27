// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <unistd.h>
// #include <arpa/inet.h>
// #include <netinet/in.h>

// #define PORT 8080

// int main()
// {
//     int sock;
//     struct sockaddr_in server_addr;
//     // char buffer[1024] = "Hello Server";
//     char buffer[2001]; 
//     memset(buffer, 'A', 2000); // Fill the buffer with 2000 'A's
//     buffer[2000] = '\0';     

//     sock = socket(AF_INET, SOCK_STREAM, 0);

//     server_addr.sin_family = AF_INET;
//     server_addr.sin_port = htons(PORT);

//     inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

//     connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));
//     send(sock, buffer, strlen(buffer), 0);
//     read(sock, buffer, sizeof(buffer));
//     printf("Server response: %s\n", buffer);
//     close(sock);
//     return 0;
// }

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h> // Necessary for shutdown()

#define PORT 8080
#define SHUTDOWN_COMMAND "shutdown"

int main()
{
    int sock;
    struct sockaddr_in server_addr;
    char buffer[1024]; // Small buffer is sufficient for the response

    // Set the buffer content to the shutdown command
    char *command = SHUTDOWN_COMMAND;
    
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation error");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection Failed");
        return 1;
    }
    
    // 1. Send the shutdown command
    send(sock, command, strlen(command), 0);
    
    // 2. Crucial Step: Signal EOF to the server's read loop
    // This allows the server's chunked reading to terminate correctly.
    shutdown(sock, SHUT_WR);
    
    // 3. Read the server's response ("Hello from server")
    int bytes_received = read(sock, buffer, sizeof(buffer) - 1);
    
    if (bytes_received > 0) {
        buffer[bytes_received] = '\0'; // Null-terminate for safe printing
        printf("Server response: %s\n", buffer);
    } else {
        printf("No response or error received.\n");
    }

    close(sock);
    return 0;
}