#include <assert.h>
#include <stdio.h>
#include "registry.h"

static void test_add_find_and_duplicate(void)
{
    Registry registry = {0};

    registry_init(&registry);

    assert(registry_add(&registry, 1, "node-a", "192.0.2.1",
                        NODE_STATE_ONLINE, "0.1.0"));
    assert(registry.count == 1);
    assert(registry_find(&registry, 1) != NULL);
    assert(!registry_add(&registry, 1, "node-duplicate", "192.0.2.2",
                         NODE_STATE_ONLINE, "0.1.0"));

    registry_destroy(&registry);
}

static void test_reject_invalid_input(void)
{
    Registry registry = {0};

    registry_init(&registry);

    assert(!registry_add(&registry, 1, "node-a", "not-an-ip",
                         NODE_STATE_ONLINE, "0.1.0"));
    assert(!registry_add(&registry, 1, "node-a", "192.0.2.1",
                         (NodeState)99, "0.1.0"));
    assert(!registry_add(&registry, 1, "", "192.0.2.1",
                         NODE_STATE_ONLINE, "0.1.0"));
    assert(registry.count == 0);

    registry_destroy(&registry);
}

static void test_capacity_and_remove(void)
{
    Registry registry = {0};
    int i;
    char name[16];

    registry_init(&registry);

    for (i = 1; i <= REGISTRY_CAPACITY; i++) {
        (void)snprintf(name, sizeof(name), "node-%d", i);
        assert(registry_add(&registry, i, name, "192.0.2.10",
                            NODE_STATE_UNKNOWN, "0.1.0"));
    }

    assert(registry.count == REGISTRY_CAPACITY);
    assert(!registry_add(&registry, 11, "overflow", "192.0.2.11",
                         NODE_STATE_UNKNOWN, "0.1.0"));

    assert(registry_remove(&registry, 10));
    assert(registry.count == REGISTRY_CAPACITY - 1);
    assert(registry_find(&registry, 10) == NULL);
    assert(!registry_remove(&registry, 10));

    registry_destroy(&registry);
}

static void test_init_and_destroy_are_idempotent(void)
{
    Registry registry = {0};

    registry_init(&registry);
    assert(registry_add(&registry, 1, "node-a", "2001:db8::1",
                        NODE_STATE_ONLINE, "0.1.0"));

    registry_init(&registry);
    assert(registry.count == 1);
    assert(registry_find(&registry, 1) != NULL);

    registry_destroy(&registry);
    registry_destroy(&registry);
    assert(registry.count == 0);
    assert(registry.head == NULL);

    assert(registry_add(&registry, 2, "node-b", "192.0.2.2",
                        NODE_STATE_UNKNOWN, "0.1.0"));
    registry_destroy(&registry);
}

int main(void)
{
    test_add_find_and_duplicate();
    test_reject_invalid_input();
    test_capacity_and_remove();
    test_init_and_destroy_are_idempotent();

    puts("All registry tests passed.");
    return 0;
}
