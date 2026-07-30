#include <unistd.h>

#define PORT 8080

// Khai báo tên hàm từ server.c
int init_server_socket(int port);
void start_server_loop(int server_fd);

int main()
{
    int server_fd = init_server_socket(PORT);
    start_server_loop(server_fd);
    close(server_fd);
    return 0;
}