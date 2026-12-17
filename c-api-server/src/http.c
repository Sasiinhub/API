#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "http.h"

int parse_http_request(const char *raw_request, HttpRequest *req) {
    // Initialize struct with zeros
    memset(req, 0, sizeof(HttpRequest));

    // Safely parse the request line: e.g. "GET /api/health HTTP/1.1"
    // %7s and %255s strictly prevent buffer overflow attacks
    if (sscanf(raw_request, "%7s %255s", req->method, req->path) != 2) {
        return -1;
    }

    // Locate the body (separated from headers by an empty line "\r\n\r\n")
    const char *body_start = strstr(raw_request, "\r\n\r\n");
    if (body_start != NULL) {
        body_start += 4; // Skip past "\r\n\r\n"
        strncpy(req->body, body_start, MAX_BODY_LEN - 1);
    }

    return 0;
}

void send_http_response(int client_fd, int status_code, const char *status_text, const char *content_type, const char *body) {
    char header[512];
    int body_len = strlen(body);

    // Format strict HTTP/1.1 headers with \r\n
    int header_len = snprintf(
        header, sizeof(header),
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %d\r\n"
        "Connection: close\r\n"
        "\r\n",
        status_code, status_text, content_type, body_len
    );

    // Send headers first, then body
    write(client_fd, header, header_len);
    write(client_fd, body, body_len);
}
