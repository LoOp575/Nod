#include "protocol.h"

static void put_u16(unsigned char *out, uint16_t value)
{
    out[0] = (unsigned char)(value >> 8);
    out[1] = (unsigned char)value;
}

static void put_u32(unsigned char *out, uint32_t value)
{
    out[0] = (unsigned char)(value >> 24);
    out[1] = (unsigned char)(value >> 16);
    out[2] = (unsigned char)(value >> 8);
    out[3] = (unsigned char)value;
}

static uint16_t get_u16(const unsigned char *in)
{
    return (uint16_t)(((uint16_t)in[0] << 8) | (uint16_t)in[1]);
}

static uint32_t get_u32(const unsigned char *in)
{
    return ((uint32_t)in[0] << 24) |
           ((uint32_t)in[1] << 16) |
           ((uint32_t)in[2] << 8) |
           (uint32_t)in[3];
}

int nod_message_type_valid(uint16_t type)
{
    return type == NOD_MSG_HELLO ||
           type == NOD_MSG_HEARTBEAT ||
           type == NOD_MSG_STATUS;
}

int nod_header_encode(const NodHeader *header, unsigned char out[NOD_HEADER_SIZE])
{
    if (header == NULL || out == NULL ||
        header->magic != NOD_PROTOCOL_MAGIC ||
        header->version != NOD_PROTOCOL_VERSION ||
        !nod_message_type_valid(header->type) ||
        header->payload_length > NOD_MAX_PAYLOAD) {
        return 0;
    }

    put_u32(out, header->magic);
    put_u16(out + 4, header->version);
    put_u16(out + 6, header->type);
    put_u32(out + 8, header->payload_length);
    return 1;
}

int nod_header_decode(const unsigned char in[NOD_HEADER_SIZE], NodHeader *header)
{
    NodHeader decoded;

    if (in == NULL || header == NULL) {
        return 0;
    }

    decoded.magic = get_u32(in);
    decoded.version = get_u16(in + 4);
    decoded.type = get_u16(in + 6);
    decoded.payload_length = get_u32(in + 8);

    if (decoded.magic != NOD_PROTOCOL_MAGIC ||
        decoded.version != NOD_PROTOCOL_VERSION ||
        !nod_message_type_valid(decoded.type) ||
        decoded.payload_length > NOD_MAX_PAYLOAD) {
        return 0;
    }

    *header = decoded;
    return 1;
}
