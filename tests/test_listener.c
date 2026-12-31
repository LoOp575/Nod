#define _POSIX_C_SOURCE 200112L

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#include "listener.h"
#include "protocol.h"
#include "transport.h"

int main(void)
{
    int server_fd;
    int client_fd;
    int accepted_fd;
    struct sockaddr_in address;
    socklen_t address_length = sizeof(address);
    char service[16];
    const char payload[] = "node-test";
    char received[32] = {0};
    NodHeader header;

    server_fd = nod_tcp_listen_loopback("0", 4);
    assert(server_fd >= 0);

    memset(&address, 0, sizeof(address));
    assert(getsockname(server_fd, (struct sockaddr *)&address,
                       &address_length) == 0);
    (void)snprintf(service, sizeof(service), "%u",
                   (unsigned int)ntohs(address.sin_port));

    client_fd = nod_tcp_connect("127.0.0.1", service);
    assert(client_fd >= 0);

    accepted_fd = nod_tcp_accept_one(server_fd);
    assert(accepted_fd >= 0);

    assert(nod_frame_send(client_fd, NOD_MSG_HELLO,
                          payload, (uint32_t)(sizeof(payload) - 1)));
    assert(nod_frame_receive(accepted_fd, &header, received,
                             sizeof(received)));
    assert(header.type == NOD_MSG_HELLO);
    assert(header.payload_length == sizeof(payload) - 1);
    assert(memcmp(received, payload, sizeof(payload) - 1) == 0);

    close(accepted_fd);
    close(client_fd);
    close(server_fd);

    puts("All loopback listener tests passed.");
    return 0;
}
