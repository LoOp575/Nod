#define _DEFAULT_SOURCE

#include "interface.h"

#include <arpa/inet.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>

static unsigned int mask_prefix_length(const struct sockaddr *mask)
{
    const unsigned char *bytes;
    size_t length;
    size_t i;
    unsigned int prefix = 0;
    int saw_zero = 0;

    if (mask == NULL) {
        return 0;
    }

    if (mask->sa_family == AF_INET) {
        const struct sockaddr_in *address =
            (const struct sockaddr_in *)mask;
        bytes = (const unsigned char *)&address->sin_addr;
        length = sizeof(address->sin_addr);
    } else if (mask->sa_family == AF_INET6) {
        const struct sockaddr_in6 *address =
            (const struct sockaddr_in6 *)mask;
        bytes = (const unsigned char *)&address->sin6_addr;
        length = sizeof(address->sin6_addr);
    } else {
        return 0;
    }

    for (i = 0; i < length; i++) {
        unsigned int bit;

        for (bit = 0; bit < 8; bit++) {
            int set = (bytes[i] & (0x80u >> bit)) != 0;

            if (set && saw_zero) {
                return prefix;
            }

            if (set) {
                prefix++;
            } else {
                saw_zero = 1;
            }
        }
    }

    return prefix;
}

int interface_snapshot(
    NodInterfaceInfo *items,
    size_t capacity,
    size_t *count
)
{
    struct ifaddrs *addresses;
    struct ifaddrs *current;
    size_t used = 0;
    int result = 1;

    if (count == NULL || (capacity > 0 && items == NULL)) {
        return 0;
    }

    *count = 0;

    if (getifaddrs(&addresses) != 0) {
        return 0;
    }

    for (current = addresses; current != NULL; current = current->ifa_next) {
        NodInterfaceInfo item;
        int family;

        if (current->ifa_addr == NULL || current->ifa_name == NULL) {
            continue;
        }

        family = current->ifa_addr->sa_family;
        if (family != AF_INET && family != AF_INET6) {
            continue;
        }

        if (used >= capacity) {
            result = 0;
            break;
        }

        memset(&item, 0, sizeof(item));

        if (snprintf(item.name, sizeof(item.name), "%s",
                     current->ifa_name) >= (int)sizeof(item.name)) {
            result = 0;
            break;
        }

        item.family = family == AF_INET
            ? NOD_IF_FAMILY_IPV4
            : NOD_IF_FAMILY_IPV6;

        if (inet_ntop(family,
                      family == AF_INET
                          ? (const void *)&((struct sockaddr_in *)
                                current->ifa_addr)->sin_addr
                          : (const void *)&((struct sockaddr_in6 *)
                                current->ifa_addr)->sin6_addr,
                      item.address, sizeof(item.address)) == NULL) {
            continue;
        }

        if (current->ifa_netmask != NULL) {
            const void *mask_address = family == AF_INET
                ? (const void *)&((struct sockaddr_in *)
                      current->ifa_netmask)->sin_addr
                : (const void *)&((struct sockaddr_in6 *)
                      current->ifa_netmask)->sin6_addr;

            if (inet_ntop(family, mask_address,
                          item.netmask, sizeof(item.netmask)) == NULL) {
                item.netmask[0] = '\0';
            }

            item.prefix_length = mask_prefix_length(current->ifa_netmask);
        }

        item.flags = current->ifa_flags;
        item.is_up = (current->ifa_flags & IFF_UP) != 0;
#ifdef IFF_RUNNING
        item.is_running = (current->ifa_flags & IFF_RUNNING) != 0;
#else
        item.is_running = item.is_up;
#endif
        item.is_loopback = (current->ifa_flags & IFF_LOOPBACK) != 0;

        items[used++] = item;
    }

    freeifaddrs(addresses);
    *count = used;
    return result;
}

void interface_print(const NodInterfaceInfo *items, size_t count)
{
    size_t i;

    if (items == NULL && count != 0) {
        return;
    }

    printf("Local interfaces: %zu address record(s)\n", count);

    for (i = 0; i < count; i++) {
        printf(
            "%s %s/%u address=%s netmask=%s up=%s running=%s loopback=%s\n",
            items[i].name,
            items[i].family == NOD_IF_FAMILY_IPV4 ? "IPv4" : "IPv6",
            items[i].prefix_length,
            items[i].address,
            items[i].netmask[0] != '\0' ? items[i].netmask : "unknown",
            items[i].is_up ? "yes" : "no",
            items[i].is_running ? "yes" : "no",
            items[i].is_loopback ? "yes" : "no"
        );
    }
}
