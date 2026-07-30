#include <stdio.h>
#include <string.h>

// Struct lưu thông tin request
typedef struct
{
    char method[10];
    char path[100];
} HttpRequest;

// Hàm parse chuỗi HTTP
int parse_http_request(const char *raw_buffer, HttpRequest *req)
{
    if (raw_buffer == NULL || req == NULL)
        return -1;

    memset(req->method, 0, sizeof(req->method));
    memset(req->path, 0, sizeof(req->path));

    if (sscanf(raw_buffer, "%s %s", req->method, req->path) < 2)
    {
        return -1;
    }

    return 0;
}