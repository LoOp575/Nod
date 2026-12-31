#ifndef NOD_TRANSPORT_H
#define NOD_TRANSPORT_H

#include <stddef.h>
#include <stdint.h>

#include "protocol.h"

/* Open an outbound TCP connection to a numeric port or service name. */
int nod_tcp_connect(const char *host, const char *service);

/* Send or receive one validated Nod frame on an already-connected socket. */
int nod_frame_send(int fd, uint16_t type, const void *payload, uint32_t length);
int nod_frame_receive(
    int fd,
    NodHeader *header,
    void *payload,
    size_t payload_capacity
);

#endif
