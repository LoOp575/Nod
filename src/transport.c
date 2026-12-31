#define _POSIX_C_SOURCE 200112L

#include "transport.h"

#include <errno.h>
#include <netdb.h>
#include <stdint.h>
#include <sys/socket.h>
#include <unistd.h>

static int write_all(int fd, const void *buffer, size_t length)
{
    const unsigned char *bytes = (const unsigned char *)buffer;
    size_t sent = 0;

    while (sent < length) {
        ssize_t count = send(fd, bytes + sent, length - sent, 0);

        if (count < 0 && errno == EINTR) {
            continue;
        }
        if (count <= 0) {
            return 0;
        }
        sent += (size_t)count;
    }

    return 1;
}

static int read_all(int fd, void *buffer, size_t length)
{
    unsigned char *bytes = (unsigned char *)buffer;
    size_t received = 0;

    while (received < length) {
        ssize_t count = recv(fd, bytes + received, length - received, 0);

        if (count < 0 && errno == EINTR) {
            continue;
        }
        if (count <= 0) {
            return 0;
        }
        received += (size_t)count;
    }

    return 1;
}

int nod_tcp_connect(const char *host, const char *service)
{
    struct addrinfo hints;
    struct addrinfo *results = NULL;
    struct addrinfo *current;
    int fd = -1;
    int status;

    if (host == NULL || service == NULL || host[0] == '\0' ||
        service[0] == '\0') {
        return -1;
    }

    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    hints.ai_flags = 0;
    hints.ai_addrlen = 0;
    hints.ai_addr = NULL;
    hints.ai_canonname = NULL;
    hints.ai_next = NULL;

    status = getaddrinfo(host, service, &hints, &results);
    if (status != 0) {
        return -1;
    }

    for (current = results; current != NULL; current = current->ai_next) {
        fd = socket(current->ai_family, current->ai_socktype,
                    current->ai_protocol);
        if (fd < 0) {
            continue;
        }

        if (connect(fd, current->ai_addr, current->ai_addrlen) == 0) {
            break;
        }

        close(fd);
        fd = -1;
    }

    freeaddrinfo(results);
    return fd;
}

int nod_frame_send(int fd, uint16_t type, const void *payload, uint32_t length)
{
    NodHeader header;
    unsigned char wire_header[NOD_HEADER_SIZE];

    if (fd < 0 || length > NOD_MAX_PAYLOAD ||
        (length > 0 && payload == NULL)) {
        return 0;
    }

    header.magic = NOD_PROTOCOL_MAGIC;
    header.version = NOD_PROTOCOL_VERSION;
    header.type = type;
    header.payload_length = length;

    if (!nod_header_encode(&header, wire_header)) {
        return 0;
    }

    if (!write_all(fd, wire_header, sizeof(wire_header))) {
        return 0;
    }

    return length == 0 || write_all(fd, payload, length);
}

int nod_frame_receive(
    int fd,
    NodHeader *header,
    void *payload,
    size_t payload_capacity
)
{
    unsigned char wire_header[NOD_HEADER_SIZE];
    NodHeader decoded;

    if (fd < 0 || header == NULL ||
        !read_all(fd, wire_header, sizeof(wire_header)) ||
        !nod_header_decode(wire_header, &decoded)) {
        return 0;
    }

    if ((size_t)decoded.payload_length > payload_capacity ||
        (decoded.payload_length > 0 && payload == NULL)) {
        return 0;
    }

    if (decoded.payload_length > 0 &&
        !read_all(fd, payload, decoded.payload_length)) {
        return 0;
    }

    *header = decoded;
    return 1;
}
