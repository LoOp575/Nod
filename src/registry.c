#include "registry.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int copy_field(char *destination, size_t capacity, const char *source)
{
    size_t length;

    if (destination == NULL || source == NULL || capacity == 0) {
        return 0;
    }

    length = strlen(source);
    if (length >= capacity) {
        return 0;
    }

    memcpy(destination, source, length + 1);
    return 1;
}

const char *node_state_name(NodeState state)
{
    switch (state) {
    case NODE_STATE_ONLINE:
        return "ONLINE";
    case NODE_STATE_DEGRADED:
        return "DEGRADED";
    case NODE_STATE_OFFLINE:
        return "OFFLINE";
    case NODE_STATE_UNKNOWN:
    default:
        return "UNKNOWN";
    }
}

void registry_init(Registry *registry)
{
    if (registry == NULL) {
        return;
    }

    registry->head = NULL;
    registry->count = 0;
    registry->capacity = REGISTRY_CAPACITY;
}

const Node *registry_find(const Registry *registry, int id)
{
    const Node *current;

    if (registry == NULL) {
        return NULL;
    }

    current = registry->head;
    while (current != NULL) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }

    return NULL;
}

int registry_add(
    Registry *registry,
    int id,
    const char *name,
    const char *ip,
    NodeState state,
    const char *version
)
{
    Node *node;

    if (registry == NULL || name == NULL || ip == NULL || version == NULL) {
        return 0;
    }

    if (id <= 0 || registry->count >= registry->capacity) {
        return 0;
    }

    if (registry_find(registry, id) != NULL) {
        return 0;
    }

    node = calloc(1, sizeof(*node));
    if (node == NULL) {
        return 0;
    }

    node->id = id;
    node->state = state;

    if (!copy_field(node->name, sizeof(node->name), name) ||
        !copy_field(node->ip, sizeof(node->ip), ip) ||
        !copy_field(node->version, sizeof(node->version), version)) {
        free(node);
        return 0;
    }

    node->next = registry->head;
    registry->head = node;
    registry->count++;

    return 1;
}

int registry_remove(Registry *registry, int id)
{
    Node *current;
    Node *previous = NULL;

    if (registry == NULL) {
        return 0;
    }

    current = registry->head;

    while (current != NULL) {
        if (current->id == id) {
            if (previous == NULL) {
                registry->head = current->next;
            } else {
                previous->next = current->next;
            }

            free(current);
            registry->count--;
            return 1;
        }

        previous = current;
        current = current->next;
    }

    return 0;
}

void registry_print(const Registry *registry)
{
    const Node *current;

    if (registry == NULL) {
        return;
    }

    printf("Registry: %zu/%zu node(s)\n",
           registry->count, registry->capacity);

    current = registry->head;
    while (current != NULL) {
        printf(
            "id=%d name=%s ip=%s state=%s version=%s\n",
            current->id,
            current->name,
            current->ip,
            node_state_name(current->state),
            current->version
        );

        current = current->next;
    }
}

void registry_destroy(Registry *registry)
{
    Node *current;

    if (registry == NULL) {
        return;
    }

    current = registry->head;
    while (current != NULL) {
        Node *next = current->next;
        free(current);
        current = next;
    }

    registry->head = NULL;
    registry->count = 0;
}
