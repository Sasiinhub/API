#include <stdio.h>
#include <string.h>
#include "router.h"

// Private array storing up to 64 routes (encapsulated inside router.c)
static Route route_table[MAX_ROUTES];
static int route_count = 0;

// Helper function used by both router_get and router_post
static void register_route(const char *method, const char *path, RouteHandler handler) {
    if (route_count >= MAX_ROUTES) {
        fprintf(stderr, "Error: Maximum route limit reached!\n");
        return;
    }

    strncpy(route_table[route_count].method, method, MAX_METHOD_LEN - 1);
    strncpy(route_table[route_count].path, path, MAX_PATH_LEN - 1);
    route_table[route_count].handler = handler;
    route_count++;
}

void router_get(const char *path, RouteHandler handler) {
    register_route("GET", path, handler);
}

void router_post(const char *path, RouteHandler handler) {
    register_route("POST", path, handler);
}

void router_dispatch(int client_fd, const HttpRequest *req) {
    // Search the route table for an exact match
    for (int i = 0; i < route_count; i++) {
        if (strcmp(route_table[i].method, req->method) == 0 &&
            strcmp(route_table[i].path, req->path) == 0) {
            
            // Call the matched handler function!
            route_table[i].handler(client_fd, req);
            return;
        }
    }

    // If no route matched, automatically return 404 JSON
    send_http_response(client_fd, 404, "Not Found", "application/json", "{\"error\":\"Route not found\"}");
}
