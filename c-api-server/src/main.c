#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include "http.h"
#include "router.h"

#define PORT 8080
#define BUFFER_SIZE 8192

// --- API CONTROLLERS / HANDLERS ---

void handle_home(int client_fd, const HttpRequest *req) {
    (void)req; // Silences "unused parameter" compiler warning
    send_http_response(client_fd, 200, "OK", "text/html", "<h2>C API Framework is Live!</h2>");
}

void handle_health(int client_fd, const HttpRequest *req) {
    (void)req;
    send_http_response(client_fd, 200, "OK", "application/json", "{\"status\":\"healthy\",\"architecture\":\"modular-c\"}");
}

void handle_echo_post(int client_fd, const HttpRequest *req) {
    // Echoes back whatever body the client sent in a POST request
    char response_body[BUFFER_SIZE];
    snprintf(response_body, sizeof(response_body), "{\"received_body\":\"%s\"}", req->body);
    send_http_response(client_fd, 201, "Created", "application/json", response_body);
}

// --- NETWORK CONNECTION HANDLER ---

void handle_client(int client_fd) {
    char buffer[BUFFER_SIZE] = {0};
    ssize_t bytes_read = read(client_fd, buffer, BUFFER_SIZE - 1);

    if (bytes_read <= 0) {
        close(client_fd);
        return;
    }

    HttpRequest req;
    if (parse_http_request(buffer, &req) < 0) {
        send_http_response(client_fd, 400, "Bad Request", "application/json", "{\"error\":\"Malformed HTTP request\"}");
        close(client_fd);
        return;
    }

    printf("[%s] %s\n", req.method, req.path);

    // Let the router decide which handler to execute!
    router_dispatch(client_fd, &req);

    close(client_fd);
}

int main() {
    // 1. Register your API endpoints cleanly
    router_get("/", handle_home);
    router_get("/api/health", handle_health);
    router_post("/api/echo", handle_echo_post);

    // 2. Start the TCP server
    int server_fd;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 128) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Modular C API Server listening on http://localhost:%d\n", PORT);

    while (1) {
        int client_fd = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen);
        if (client_fd < 0) continue;
        handle_client(client_fd);
    }

    close(server_fd);
    return 0;
}




/*
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include "http.h"

#define PORT 8080
#define BUFFER_SIZE 8192

void handle_client(int client_fd) {
    char buffer[BUFFER_SIZE] = {0};
    ssize_t bytes_read = read(client_fd, buffer, BUFFER_SIZE - 1);

    if (bytes_read <= 0) {
        close(client_fd);
        return;
    }

    HttpRequest req;
    if (parse_http_request(buffer, &req) < 0) {
        send_http_response(client_fd, 400, "Bad Request", "application/json", "{\"error\":\"Malformed HTTP request\"}");
        close(client_fd);
        return;
    }

    printf("[%s] %s\n", req.method, req.path);

    // --- API ROUTING ---
    if (strcmp(req.method, "GET") == 0 && strcmp(req.path, "/") == 0) {
        send_http_response(client_fd, 200, "OK", "text/html", "<h2>C API Server is Running!</h2>");
    } 
    else if (strcmp(req.method, "GET") == 0 && strcmp(req.path, "/api/health") == 0) {
        send_http_response(client_fd, 200, "OK", "application/json", "{\"status\":\"healthy\",\"engine\":\"pure-c\"}");
    } 
    else {
        send_http_response(client_fd, 404, "Not Found", "application/json", "{\"error\":\"Route not found\"}");
    }

    close(client_fd);
}

int main() {
    int server_fd;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    // Fixed check: socket() returns -1 on error, not 0
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 128) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Pure C API Server listening on http://localhost:%d\n", PORT);

    while (1) {
        int client_fd = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen);
        if (client_fd < 0) {
            perror("Accept failed");
            continue;
        }
        handle_client(client_fd);
    }

    close(server_fd);
    return 0;
}
*/
