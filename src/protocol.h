#ifndef NOD_PROTOCOL_H
#define NOD_PROTOCOL_H

#include <stddef.h>
#include <stdint.h>

#define NOD_PROTOCOL_MAGIC UINT32_C(0x4E4F4431)
#define NOD_PROTOCOL_VERSION UINT16_C(1)
#define NOD_HEADER_SIZE 12u
#define NOD_MAX_PAYLOAD 4096u

typedef enum {
    NOD_MSG_HELLO = 1,
    NOD_MSG_HEARTBEAT = 2,
    NOD_MSG_STATUS = 3
} NodMessageType;

typedef struct {
    uint32_t magic;
    uint16_t version;
    uint16_t type;
    uint32_t payload_length;
} NodHeader;

/* Encode/decode the fixed 12-byte wire header in network byte order. */
int nod_header_encode(const NodHeader *header, unsigned char out[NOD_HEADER_SIZE]);
int nod_header_decode(const unsigned char in[NOD_HEADER_SIZE], NodHeader *header);
int nod_message_type_valid(uint16_t type);

#endif
