#ifndef NOD_NODE_H
#define NOD_NODE_H

#define NODE_NAME_MAX 32
#define NODE_IP_MAX 46
#define NODE_VERSION_MAX 16

typedef enum {
    NODE_STATE_UNKNOWN = 0,
    NODE_STATE_ONLINE,
    NODE_STATE_DEGRADED,
    NODE_STATE_OFFLINE
} NodeState;

typedef struct Node {
    int id;
    char name[NODE_NAME_MAX];
    char ip[NODE_IP_MAX];
    NodeState state;
    char version[NODE_VERSION_MAX];
    struct Node *next;
} Node;

const char *node_state_name(NodeState state);

#endif
