#ifndef HTTP_H
#define HTTP_H

#define MAX_METHOD_LEN 8
#define MAX_PATH_LEN 256
#define MAX_BODY_LEN 4096

typedef struct {
    char method[MAX_METHOD_LEN];
    char path[MAX_PATH_LEN];
    char body[MAX_BODY_LEN];
} HttpRequest;

// Parses raw buffer into an HttpRequest struct. Returns 0 on success, -1 on bad request.
int parse_http_request(const char *raw_request, HttpRequest *req);

// Formats and sends a valid HTTP/1.1 response over the client socket
void send_http_response(int client_fd, int status_code, const char *status_text, const char *content_type, const char *body);

#endif
