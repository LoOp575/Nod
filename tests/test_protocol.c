#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "protocol.h"

int main(void)
{
    NodHeader original = {
        NOD_PROTOCOL_MAGIC,
        NOD_PROTOCOL_VERSION,
        NOD_MSG_HEARTBEAT,
        3
    };
    NodHeader decoded = {0};
    unsigned char wire[NOD_HEADER_SIZE];

    assert(nod_header_encode(&original, wire));
    assert(nod_header_decode(wire, &decoded));
    assert(decoded.magic == original.magic);
    assert(decoded.version == original.version);
    assert(decoded.type == original.type);
    assert(decoded.payload_length == original.payload_length);

    wire[0] = 0;
    assert(!nod_header_decode(wire, &decoded));

    original.type = 99;
    assert(!nod_header_encode(&original, wire));

    original.type = NOD_MSG_STATUS;
    original.payload_length = NOD_MAX_PAYLOAD + 1u;
    assert(!nod_header_encode(&original, wire));

    assert(nod_message_type_valid(NOD_MSG_HELLO));
    assert(!nod_message_type_valid(99));

    puts("All protocol tests passed.");
    return 0;
}
