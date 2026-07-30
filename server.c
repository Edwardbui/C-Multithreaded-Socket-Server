#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 2048

typedef struct
{
    char method[10];
    char path[100];
} HttpRequest;

int parse_http_request(const char *raw_buffer, HttpRequest *req);
void send_http_response(int client_sock, const HttpRequest *req);

// Hàm xử lý Client
void *handle_client(void *client_socket_ptr)
{
    int client_sock = *(int *)client_socket_ptr;
    free(client_socket_ptr);

    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    ssize_t bytes_read = read(client_sock, buffer, BUFFER_SIZE - 1);
    if (bytes_read <= 0)
    {
        close(client_sock);
        return NULL;
    }

    HttpRequest req;
    if (parse_http_request(buffer, &req) == 0)
    {
        printf("[REQUEST] Method: %s | Path: %s (Socket FD: %d)\n", req.method, req.path, client_sock);
        send_http_response(client_sock, &req);
    }

    close(client_sock);
    printf("[INFO] Closed connection on Socket FD: %d\n", client_sock);
    return NULL;
}

int init_server_socket(int port)
{
    int server_fd;
    struct sockaddr_in address;
    int opt = 1;

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("[FATAL] Socket creation failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)))
    {
        perror("[ERROR] setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        perror("[FATAL] Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 10) < 0)
    {
        perror("[FATAL] Listen failed");
        exit(EXIT_FAILURE);
    }

    return server_fd;
}

void start_server_loop(int server_fd)
{
    printf("[SUCCESS] C HTTP Server running on http://127.0.0.1:%d\n", PORT);
    printf("[INFO] Waiting for incoming connections...\n");

    while (1)
    {
        struct sockaddr_in client_addr;
        socklen_t addrlen = sizeof(client_addr);

        int *new_sock = malloc(sizeof(int));
        *new_sock = accept(server_fd, (struct sockaddr *)&client_addr, &addrlen);

        if (*new_sock < 0)
        {
            perror("[ERROR] Accept failed");
            free(new_sock);
            continue;
        }

        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void *)new_sock) < 0)
        {
            perror("[ERROR] Could not create thread");
            free(new_sock);
            continue;
        }

        pthread_detach(thread_id);
    }
}