#include <stdio.h>
#include <string.h>
#include <unistd.h>

typedef struct
{
    char method[10];
    char path[100];
} HttpRequest;

void send_http_response(int client_sock, const HttpRequest *req)
{
    if (strcmp(req->path, "/") == 0 || strcmp(req->path, "/index.html") == 0)
    {
        // 200 OK
        char http_header[] =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html; charset=UTF-8\r\n"
            "Connection: close\r\n\r\n";

        char html_body[] =
            "<html><body>"
            "<h1>Welcome to Home Page (200 OK)</h1>"
            "</body></html>";

        write(client_sock, http_header, strlen(http_header));
        write(client_sock, html_body, strlen(html_body));
    }
    else
    {
        // 404 Not Found
        char http_header[] =
            "HTTP/1.1 404 Not Found\r\n"
            "Content-Type: text/html; charset=UTF-8\r\n"
            "Connection: close\r\n\r\n";

        char html_body[] =
            "<html><body>"
            "<h1>404 - Page Not Found</h1>"
            "<p>The requested URL was not found on this C HTTP server.</p>"
            "</body></html>";

        write(client_sock, http_header, strlen(http_header));
        write(client_sock, html_body, strlen(html_body));
    }
}