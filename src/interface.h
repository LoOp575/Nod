#ifndef NOD_INTERFACE_H
#define NOD_INTERFACE_H

#include <stddef.h>

#define NOD_IF_NAME_MAX 64
#define NOD_IF_ADDR_MAX 46
#define NOD_IF_MAX 32

typedef enum {
    NOD_IF_FAMILY_IPV4 = 4,
    NOD_IF_FAMILY_IPV6 = 6
} NodInterfaceFamily;

typedef struct {
    char name[NOD_IF_NAME_MAX];
    NodInterfaceFamily family;
    char address[NOD_IF_ADDR_MAX];
    char netmask[NOD_IF_ADDR_MAX];
    unsigned int prefix_length;
    unsigned int flags;
    int is_up;
    int is_running;
    int is_loopback;
} NodInterfaceInfo;

/*
 * Read addresses assigned to this machine's local interfaces.
 * One record is returned per IPv4/IPv6 address.
 *
 * Returns 1 on success, 0 on error or when capacity is insufficient.
 * On entry, *count is reset to zero. If capacity is insufficient,
 * the output may contain a partial snapshot and *count is the number
 * of records copied.
 */
int interface_snapshot(
    NodInterfaceInfo *items,
    size_t capacity,
    size_t *count
);

void interface_print(const NodInterfaceInfo *items, size_t count);

#endif
