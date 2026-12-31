#define _POSIX_C_SOURCE 200112L

#include "listener.h"

#include <errno.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

int nod_tcp_listen_loopback(const char *service, int backlog)
{
    struct addrinfo hints;
    struct addrinfo *results = 0;
    struct addrinfo *current;
    int listen_fd = -1;
    int status;

    if (service == 0 || service[0] == '\0' || backlog < 1) {
        return -1;
    }

    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    hints.ai_flags = AI_NUMERICSERV;
    hints.ai_addrlen = 0;
    hints.ai_addr = 0;
    hints.ai_canonname = 0;
    hints.ai_next = 0;

    status = getaddrinfo("127.0.0.1", service, &hints, &results);
    if (status != 0) {
        return -1;
    }

    for (current = results; current != 0; current = current->ai_next) {
        int reuse = 1;

        listen_fd = socket(current->ai_family, current->ai_socktype,
                           current->ai_protocol);
        if (listen_fd < 0) {
            continue;
        }

        (void)setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR,
                         &reuse, sizeof(reuse));

        if (bind(listen_fd, current->ai_addr, current->ai_addrlen) == 0 &&
            listen(listen_fd, backlog) == 0) {
            break;
        }

        close(listen_fd);
        listen_fd = -1;
    }

    freeaddrinfo(results);
    return listen_fd;
}

int nod_tcp_accept_one(int listen_fd)
{
    int client_fd;

    if (listen_fd < 0) {
        return -1;
    }

    do {
        client_fd = accept(listen_fd, 0, 0);
    } while (client_fd < 0 && errno == EINTR);

    return client_fd;
}
