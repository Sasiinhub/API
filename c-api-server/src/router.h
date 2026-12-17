#ifndef ROUTER_H
#define ROUTER_H

#include "http.h"

#define MAX_ROUTES 64

// Define a "RouteHandler" type: a function that takes client_fd and HttpRequest*
typedef void (*RouteHandler)(int client_fd, const HttpRequest *req);

// Represents a single registered endpoint (e.g., GET /api/health)
typedef struct {
    char method[MAX_METHOD_LEN];
    char path[MAX_PATH_LEN];
    RouteHandler handler;
} Route;

// Register routes (just like app.get() and app.post() in Express)
void router_get(const char *path, RouteHandler handler);
void router_post(const char *path, RouteHandler handler);

// Finds the matching route for an incoming request and runs its handler
void router_dispatch(int client_fd, const HttpRequest *req);

#endif
