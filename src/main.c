#include <stdio.h>
#include "registry.h"

int main(void)
{
    Registry registry = {0};

    registry_init(&registry);

    if (!registry_add(
            &registry, 1, "node-lab", "192.0.2.10",
            NODE_STATE_ONLINE, "0.1.0")) {
        fprintf(stderr, "Failed to add node-lab\n");
        registry_destroy(&registry);
        return 1;
    }

    if (!registry_add(
            &registry, 2, "node-home", "2001:db8::20",
            NODE_STATE_UNKNOWN, "0.1.0")) {
        fprintf(stderr, "Failed to add node-home\n");
        registry_destroy(&registry);
        return 1;
    }

    registry_print(&registry);

    registry_destroy(&registry);
    return 0;
}
