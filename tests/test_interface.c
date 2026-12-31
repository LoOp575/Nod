#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "interface.h"

int main(void)
{
    NodInterfaceInfo items[NOD_IF_MAX];
    size_t count = 0;
    size_t i;

    assert(interface_snapshot(items, NOD_IF_MAX, &count));
    assert(count > 0);

    for (i = 0; i < count; i++) {
        assert(items[i].name[0] != '\0');
        assert(items[i].address[0] != '\0');
        assert(items[i].family == NOD_IF_FAMILY_IPV4 ||
               items[i].family == NOD_IF_FAMILY_IPV6);

        if (items[i].family == NOD_IF_FAMILY_IPV4) {
            assert(items[i].prefix_length <= 32);
        } else {
            assert(items[i].prefix_length <= 128);
        }
    }

    puts("All interface tests passed.");
    return 0;
}
