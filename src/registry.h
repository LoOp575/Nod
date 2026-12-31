#ifndef NOD_REGISTRY_H
#define NOD_REGISTRY_H

#include <stddef.h>
#include "node.h"

#define REGISTRY_CAPACITY 10

typedef struct {
    Node *head;
    size_t count;
    size_t capacity;
} Registry;

void registry_init(Registry *registry);
int registry_add(
    Registry *registry,
    int id,
    const char *name,
    const char *ip,
    NodeState state,
    const char *version
);
const Node *registry_find(const Registry *registry, int id);
int registry_remove(Registry *registry, int id);
void registry_print(const Registry *registry);
void registry_destroy(Registry *registry);

#endif
