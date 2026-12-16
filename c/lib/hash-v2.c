
#define HASHMAP_SIZE 32

unsigned int hash(const char key[10]) {
    unsigned int hash = 0;
    while (*key) {
        hash = (hash << 5) + *key++;
    }
    return hash;
}

struct HashMapLinkedListNode {
    char *key;
    void *val;
    struct HashMapLinkedListNode *next;
};

typedef struct HashMapLinkedListNode
HNode;

typedef struct HashMapLinkedListNode**
HashMap;

HashMap new_hashmap() {
    HashMap map = malloc(HASHMAP_SIZE * sizeof(struct HashMapLinkedListNode*));
    for (int i = 0; i < HASHMAP_SIZE; i++)
        map[i] = NULL;
    return map;
}

// Usage:
// void free_val(void *raw_val) {
//     Value *val = (Value *)raw_val;
//     // ... (free Value pointer)
// }
// free_hashmap(map, free_val);
void free_hashmap(HashMap map, void (*free_val)(void*)) {
    for (int i = 0; i < HASHMAP_SIZE; i++) {
        HNode *node = map[i];
        while (node) {
            HNode *next = node->next;
            free(node->key);
            free_val(node->val);
            free(node);
            node = next;
        }
    }
    free(map);
}

// Usage:
// hashmap_set(map, "key", val, free_val);
void hashmap_set(HashMap map, const char *key, void *val, void (*free_val)(void*)) {
    int entry_index = hash(key) % HASHMAP_SIZE;
    HNode *node = map[entry_index];
    HNode *new_node = malloc(sizeof(HNode));
    new_node->key = strdup(key);
    new_node->val = val;
    new_node->next = NULL;
    if (!node) {
        map[entry_index] = new_node;
        return;
    }
    while (node->next != NULL && strcmp(node->key, key) != 0)
        node = node->next;
    if (strcmp(node->key, key) == 0) {
        free_val(node->val);
        node->val = val;
        return;
    }
    assert(!node->next);
    node->next = new_node;
}

// Usage:
// Value *a = hashmap_get(map, "A");
void *hashmap_get(HashMap map, const char *key) {
    int entry_index = hash(key) % HASHMAP_SIZE;
    HNode *node = map[entry_index];
    while (node && strcmp(node->key, key) != 0)
        node = node->next;
    if (!node)
        return NULL;
    assert(strcmp(node->key, key) == 0);
    return node->val;
}
