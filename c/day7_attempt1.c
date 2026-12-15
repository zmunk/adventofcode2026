#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include "lib/parser-v1.c"
#include "lib/read-v1.c"

enum LocationType { COORDS, INTERM, RELATIVE, EXTRAP };

typedef
struct UpstreamLinkedListNode {
    char *val;
    struct UpstreamLinkedListNode *next;
} UNode;

typedef struct LocationDescription {
    enum LocationType type;
    void* val;          // possible values: Coordinates, Intermediate, Relative, Extrapolation
    char downstream[2][10]; // nodes that this node depends on

    // Upstream: nodes that depend on this node
    UNode *upstream_root;
    UNode *upstream;

} LocationDescription;

// typedef struct LocationDescriptionV2 {
//     LocationDescription **descriptions;
//     int size;
// } LocationDescriptionV2;
//

typedef
struct Coordinates {
    int x;
    int y;
} Coordinates;

typedef
struct Intermediate {
    char *a;
    char *b;
} Intermediate;

typedef
struct Relative {
    char *ref;
    int dx;
    int dy;
} Relative;

typedef
struct Extrapolation {
    char *origin;
    char *mid;
} Extrapolation;

void print_coords(void *ptr) {
    Coordinates *coords = ptr;
    printf("(%d, %d)", coords->x, coords->y);
}

void print_interm(void *ptr) {
    Intermediate *interm = ptr;
    printf("Between %s and %s", interm->a, interm->b);
}

void print_relative(void *ptr) {
    Relative *rel = ptr;
    printf("(%d, %d) relative to %s", rel->dx, rel->dy, rel->ref);
}

void print_extrap(void *ptr) {
    Extrapolation *extrap = ptr;
    printf("Extrapolation of %s -> %s -> ?", extrap->origin, extrap->mid);
}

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
    LocationDescription *val;
    struct HashMapLinkedListNode *next;
};

typedef struct HashMapLinkedListNode
HNode;

typedef struct HashMapLinkedListNode**
HashMap;

HashMap new_hashmap() {
    HashMap map = malloc(HASHMAP_SIZE * sizeof(struct HashMapLinkedListNode*));
    for (int i = 0; i < HASHMAP_SIZE; i++) {
        map[i] = NULL;
    }
    return map;
}

void free_location_description(LocationDescription *val) {
    bool verbose = false;

    if (verbose) printf("DEBUG 2000\n");

    // printf("enter free_location_description\n");
    assert(val);
    switch (val->type) {
        case (COORDS):
        case (EXTRAP):
            break;
        case (INTERM):
            free(((Intermediate *)(val->val))->a);
            free(((Intermediate *)(val->val))->b);
            break;
        case (RELATIVE):
            free(((Relative *)(val->val))->ref);
            break;
    }

    if (verbose) printf("DEBUG 2100\n");

    // printf("DEBUG 100\n");

    free(val->val);

    if (verbose) printf("DEBUG 2110\n");

    // free upstream linked list
    // UNode *unode = val->upstream_root;
    // while (unode) {
    //     if (verbose) printf("DEBUG 2120\n");
    //     assert(unode != NULL);
    //     assert(unode);
    //     // UNode *tmp = unode->next;
    //     if (verbose) printf("DEBUG 2124\n");
    //     assert(unode->next); // crashes here
    //     if (verbose) printf("DEBUG 2125\n");
    //     UNode *next = unode->next; // crashes here
    //     if (verbose) printf("DEBUG 2130\n");
    //     free(unode);
    //     if (verbose) printf("DEBUG 2140\n");
    //     unode = next;
    // }

    if (verbose) printf("DEBUG 2200\n");

    free(val);
    // printf("exit free_location_description\n");
}

void free_hashmap(HashMap map) {
    for (int i = 0; i < HASHMAP_SIZE; i++) {
        HNode *node = map[i];
        while (node) {
            HNode *next = node->next;
            free(node->key);
            free_location_description(node->val);
            free(node);
            node = next;
        }
        if (map[i] != NULL) {
        }
    }
    free(map);
}

void hashmap_set(HashMap map, char *key, LocationDescription *val) {
    int entry_index = hash(key) % HASHMAP_SIZE;
    HNode *node = map[entry_index];

    HNode *new_node = malloc(sizeof(HNode));
    new_node->key = strdup(key);
    new_node->val = val;

    if (node == NULL) {
        map[entry_index] = new_node;
        return;
    }

    while (node->next != NULL && strcmp(node->key, key) != 0)
        node = node->next;

    if (strcmp(node->key, key) == 0) {
        free_location_description(node->val);
        node->val = val;
        return;
    }
    assert(node->next == NULL);
    node->next = new_node;
}

LocationDescription *hashmap_get(HashMap map, char *key) {
    int entry_index = hash(key) % HASHMAP_SIZE;
    HNode *node = map[entry_index];
    while (node != NULL && strcmp(node->key, key) != 0)
        node = node->next;
    if (node == NULL)
        return NULL;
    assert(strcmp(node->key, key) == 0);
    return node->val;
}

// ---------------------------
// HashMap v2
// ---------------------------

struct HashMapV2LinkedListNode {
    char *key;
    bool resolved;
    int desc_count;
    LocationDescription **val;
    struct HashMapV2LinkedListNode *next;
};

typedef struct HashMapV2LinkedListNode
HNodeV2;

typedef struct HashMapV2LinkedListNode**
HashMapV2;

HashMapV2 new_hashmap_v2() {
    HashMapV2 map = malloc(HASHMAP_SIZE * sizeof(struct HashMapV2LinkedListNode*));
    for (int i = 0; i < HASHMAP_SIZE; i++)
        map[i] = NULL;
    return map;
}

void free_hashmap_value_v2(LocationDescription **val) {
    printf("not implemented (free_hashmap_value_v2)");
    exit(1);
}

void free_hashmap_v2(HashMapV2 map) {
    printf("not implemented");
    exit(1);
}

// void hashmap_set_v2(HashMapV2 map, char *key, LocationDescription **val) {
//     int entry_index = hash(key) % HASHMAP_SIZE;
//     HNodeV2 *node = map[entry_index];
//
//     HNodeV2 *new_node = malloc(sizeof(HNodeV2));
//     new_node->key = strdup(key);
//     new_node->val = val;
//
//     if (node == NULL) {
//         map[entry_index] = new_node;
//         return;
//     }
//
//     while (node->next != NULL && strcmp(node->key, key) != 0)
//         node = node->next;
//
//     if (strcmp(node->key, key) == 0) {
//         free_hashmap_value_v2(node->val);
//         node->val = val;
//         return;
//     }
//     assert(node->next == NULL);
//     node->next = new_node;
// }

// NOTE: crashes here
// create entry if doesn't exist
HNodeV2 *hashmap_get_v2(HashMapV2 map, char *key) {
    assert(key);

    bool verbose = false;
    // if (strcmp(key, "QBWTJ") == 0) {
    //     printf("\n");
    //     printf("DEBUG key: %s\n", key);
    //     verbose = true;
    // }

    // printf("key: %s\n", key);

    if (verbose) printf("DEBUG 100\n");

    int entry_index = hash(key) % HASHMAP_SIZE;

    if (verbose) printf("DEBUG entry_index: %d\n", entry_index);
    // if (entry_index == 10) {
    //     printf("DEBUG key: %s, entry_index: %d\n", key, entry_index);
    // }

    if (verbose) printf("DEBUG 110\n");

    HNodeV2 *node = map[entry_index];

    if (verbose) printf("DEBUG 120\n");

    if (node != NULL) {
        if (verbose) printf("DEBUG: node is not NULL\n");

        if (verbose) {
            assert(node->next == NULL);

        }
        // assert(
        // if (verbose) printf("DEBUG: node is not NULL\n");

        if (verbose) printf("DEBUG 130\n");

        assert(node);
        assert(node->key);
        if (verbose) printf("key: %s\n", key);
        // if (verbose) printf("node->key: %s\n", node->key);

        if (verbose) printf("DEBUG 135\n");

        while (node->next && strcmp(node->key, key) != 0) {
            assert(node->key);
            if (verbose) printf("DEBUG 136\n");
            if (verbose) printf("node->key: %s\n", node->key);
            assert(node->next);
            if (verbose) printf("DEBUG 137\n");
            node = node->next;
            if (verbose) printf("DEBUG 138\n");

            assert(node->key);
            if (verbose) printf("DEBUG 138.5\n");
            if (verbose) printf("node->key: %s\n", node->key);
            if (verbose) printf("DEBUG strcmp(node->key, key): %d\n", strcmp(node->key, key));

            if (verbose) printf("DEBUG 139\n");
        }

        if (verbose) printf("DEBUG 140\n");

        if (strcmp(node->key, key) == 0)
            return node;

        if (verbose) printf("DEBUG 150\n");
    }

    if (verbose) printf("DEBUG 200\n");

    HNodeV2 *new_node = malloc(sizeof(HNodeV2));
    assert(new_node);
    new_node->key = malloc(10);
    strncpy(new_node->key, key, sizeof(new_node->key));
    assert(new_node->key);
    // strcpy(new_node->key, key);
    new_node->resolved = false;
    new_node->desc_count = 0;
    new_node->val = malloc(0);
    new_node->next = NULL;


    if (verbose) printf("DEBUG 300\n");

    if (node == NULL) {
        map[entry_index] = new_node;
    } else {
        node->next = new_node;
    }


    if (verbose) printf("DEBUG 400\n");

    return new_node;
}

// ---------------------------

void debug_location_info(LocationDescription *desc) {
    switch (desc->type) {
        case (COORDS):
            print_coords(desc->val);
            break;
        case (INTERM):
            print_interm(desc->val);
            break;
        case (RELATIVE):
            print_relative(desc->val);
            break;
        case (EXTRAP):
            print_extrap(desc->val);
            break;
    }
}

void debug_hashmap(HashMap map) {
    HNode *node;
    for (int i = 0; i < HASHMAP_SIZE; i++) {
        node = map[i];
        while (node != NULL) {
            printf("[%s]: ", node->key);
            debug_location_info(node->val);
            printf("\n");

            printf("  Downstream: [");
            if (strlen(node->val->downstream[0]))
                printf(" %s", node->val->downstream[0]);
            if (strlen(node->val->downstream[1]))
                printf(" %s", node->val->downstream[1]);
            printf(" ]\n");

            node = node->next;
        }
    }
}

void test_hashmap() {
    HashMap locations = new_hashmap();

    LocationDescription *a_info = malloc(sizeof(LocationDescription));
    a_info->type = COORDS;
    Coordinates *coords = malloc(sizeof(Coordinates));
    coords->x = 1;
    coords->y = 3;
    a_info->val = (void *)coords;

    hashmap_set(locations, "A", a_info);

    LocationDescription *a_info_ptr = hashmap_get(locations, "A");
    assert(a_info_ptr->type == COORDS);
    printf("a: (%d, %d)\n",
            ((Coordinates *)(a_info_ptr->val))->x,
            ((Coordinates *)(a_info_ptr->val))->y);

    LocationDescription *val = hashmap_get(locations, "A");
    debug_hashmap(locations);
}

// dep depends on ref
void add_upstream(HashMap map, char *ref, char *dep) {
    LocationDescription *ref_info = hashmap_get(map, ref);
    if (ref_info == NULL) {
        // printf("Location %s not found. Skipping.\n", ref);
        return;
    }

    UNode *new_node = malloc(sizeof(UNode));
    new_node->val = dep;
    new_node->next = NULL;

    // add dep to upstream list of ref
    if (ref_info->upstream_root == NULL) {
        assert(ref_info->upstream == NULL);
        ref_info->upstream_root = new_node;
        ref_info->upstream = new_node;
    } else {
        ref_info->upstream->next = new_node;
        ref_info->upstream = ref_info->upstream->next;
    }
}

LocationDescription *create_coords_location_desc(int x, int y) {
    LocationDescription *info = malloc(sizeof(LocationDescription));

    Coordinates *coords = malloc(sizeof(Coordinates));
    coords->x = x;
    coords->y = y;

    info->type = COORDS;
    info->val = (void *)coords;
    info->upstream_root = NULL;
    info->upstream = NULL;

    return info;
}

LocationDescription *create_interm_location_desc(char *a, char *b) {
    bool verbose = false;

    // if (verbose) printf("DEBUG 400\n");

    LocationDescription *info = malloc(sizeof(LocationDescription));

    Intermediate *interm = malloc(sizeof(Intermediate));
    interm->a = malloc(10);
    strcpy(interm->a, a);
    interm->b = malloc(10);
    strcpy(interm->b, b);

    // if (verbose) printf("DEBUG 410\n");

    info->type = INTERM;
    info->val = (void *)interm;
    info->upstream_root = NULL;
    info->upstream = NULL;
    strcpy(info->downstream[0], interm->a);
    strcpy(info->downstream[1], interm->b);

    // if (verbose) printf("DEBUG 420\n");
    assert(info);

    return info;
}

LocationDescription *create_relative_location_desc(char *ref, int dx, int dy) {
    LocationDescription *info = malloc(sizeof(LocationDescription));

    Relative *rel = malloc(sizeof(Relative));
    rel->dx = dx;
    rel->dy = dy;
    rel->ref = malloc(10);
    strcpy(rel->ref, ref);

    info->type = RELATIVE;
    info->val = (void *)rel;
    info->upstream_root = NULL;
    info->upstream = NULL;
    strcpy(info->downstream[0], rel->ref);
    strcpy(info->downstream[1], "\0");

    return info;
}

LocationDescription *create_extrap_location_desc(char *origin, char *mid) {
    LocationDescription *info = malloc(sizeof(LocationDescription));

    Extrapolation *extrap = malloc(sizeof(Extrapolation));
    extrap->origin = malloc(10);
    strcpy(extrap->origin, origin);
    extrap->mid = malloc(10);
    strcpy(extrap->mid, mid);

    info->type = EXTRAP;
    info->val = (void *)extrap;
    info->upstream_root = NULL;
    info->upstream = NULL;

    return info;
}

void add_row(HashMapV2 locations, char *key, LocationDescription *info) {
    bool verbose = false;
    // if (verbose) printf("DEBUG 500\n");
    HNodeV2 *hnode = hashmap_get_v2(locations, key); // crashes here
    assert(hnode);
    // if (verbose) printf("DEBUG 505\n");
    if (info->type == COORDS)
        hnode->resolved = true;
    // if (verbose) printf("DEBUG 507\n");
    LocationDescription** re = realloc(hnode->val, (hnode->desc_count + 1) * sizeof(*hnode->val));
    assert(re != NULL);

    // if (verbose) printf("DEBUG 510\n");
    // LocationDescription** re = realloc(hnode->val, (hnode->desc_count + 1) * sizeof(LocationDescription*));

    hnode->val = re;
    hnode->desc_count++;
    // hnode->val = realloc(hnode->val, hnode->desc_count * sizeof(LocationDescription*));
    hnode->val[hnode->desc_count-1] = info;

    // if (verbose) printf("DEBUG 520\n");

    // printf("add_row\n");
    // HNodeV2 *tnode = 
    // for (int j = 0; j < hnode->desc_count; j++) {
    //     assert(hnode->val[j]);
    // }
}

HashMapV2 get_locations_v2(char *inp, bool verbose) {
    HashMapV2 locations = new_hashmap_v2();

    int i = 0;
    int line_num = 0;
    while (inp[i] != '\0') {
        char *loc = malloc(0);

        i += parse(&(inp[i]), &loc, " ");
        i += parse_literal(&(inp[i]), " is ");

        if (verbose) printf("loc: %s\n", loc);

        // 'at <x>,<y>\n'
        if (inp[i] == 'a') {
            // if (verbose) printf("DEBUG ('a')\n");

            i += parse_literal(&(inp[i]), "at ");
            int x, y;
            i += parse_int(&(inp[i]), &x, ",");
            i++;
            i += parse_int(&(inp[i]), &y, "\n");

            LocationDescription *info = create_coords_location_desc(x, y);
            add_row(locations, loc, info);

            if (verbose) printf("Location %s: Coords(%d, %d)\n", loc, x, y);
        }

        // 'between <a> and <b>
        else if (inp[i] == 'b') {

            // if (verbose) printf("DEBUG ('b')\n");

            char *a = malloc(0);
            char *b = malloc(0);

            // if (verbose) printf("DEBUG 100\n");

            i += parse_literal(&(inp[i]), "between ");
            i += parse(&(inp[i]), &a, " ");
            i += parse_literal(&(inp[i]), " and ");
            i += parse(&(inp[i]), &b, "\n");

            // if (verbose) printf("DEBUG 200\n");

            // a -> loc -> b
            LocationDescription *interm_info = create_interm_location_desc(a, b);
            // if (verbose) printf("DEBUG 205\n");
            add_row(locations, loc, interm_info); // crashes

            // if (verbose) printf("DEBUG 210\n");

            LocationDescription *extrap_info_1 = create_extrap_location_desc(b, loc); // TODO
            add_row(locations, a, extrap_info_1);

            // if (verbose) printf("DEBUG 220\n");

            LocationDescription *extrap_info_2 = create_extrap_location_desc(a, loc); // TODO
            add_row(locations, b, extrap_info_2);

            // if (verbose) printf("DEBUG 300\n");

            if (verbose) printf("Location %s: Between(%s, %s)\n", loc, a, b);
        }

        // '+/-<x>,+/-<y> from <a>'
        else {
            // if (verbose) printf("DEBUG ('%c')\n", inp[i]);

            assert(inp[i] == '+' || inp[i] == '-');

            int dx, dy;
            char *ref = malloc(0);

            i += parse_int(&(inp[i]), &dx, ",");
            i++;
            i += parse_int(&(inp[i]), &dy, " ");
            i += parse_literal(&(inp[i]), " from ");
            i += parse(&(inp[i]), &ref, "\n");

            LocationDescription *info = create_relative_location_desc(ref, dx, dy);
            add_row(locations, loc, info);

            LocationDescription *rev_info = create_relative_location_desc(loc, -dx, -dy);
            add_row(locations, ref, rev_info);

            if (verbose) printf("Location %s: Relative(%d, %d) from %s\n", loc, dx, dy, ref);
        }
        i += parse_literal(&(inp[i]), "\n");

        // hashmap_set(locations, loc, info);
        free(loc);

        line_num++;
    }
    return locations;

}


HashMap get_locations(char *inp, bool verbose) {
    HashMap locations = new_hashmap();
    int i = 0;
    int line_num = 0;
    while (inp[i] != '\0') {
        char *loc = malloc(0);
        LocationDescription *info;

        i += parse(&(inp[i]), &loc, " ");
        i += parse_literal(&(inp[i]), " is ");
        // if (verbose) printf("loc: %s\n", loc);

        // 'at <x>,<y>\n'
        if (inp[i] == 'a') {
            i += parse_literal(&(inp[i]), "at ");
            int x, y;
            i += parse_int(&(inp[i]), &x, ",");
            i++;
            i += parse_int(&(inp[i]), &y, "\n");
            info = create_coords_location_desc(x, y);
            if (verbose) printf("Location %s: Coords(%d, %d)\n", loc, x, y);
        }

        // 'between <a> and <b>
        else if (inp[i] == 'b') {
            char *a = malloc(0);
            char *b = malloc(0);

            i += parse_literal(&(inp[i]), "between ");
            i += parse(&(inp[i]), &a, " ");
            i += parse_literal(&(inp[i]), " and ");
            i += parse(&(inp[i]), &b, "\n");

            info = create_interm_location_desc(a, b);

            if (verbose) printf("Location %s: Between(%s, %s)\n", loc, a, b);
        }

        // '+/-<x>,+/-<y> from <a>'
        else {
            assert(inp[i] == '+' || inp[i] == '-');

            int dx, dy;
            char *ref = malloc(0);

            i += parse_int(&(inp[i]), &dx, ",");
            i++;
            i += parse_int(&(inp[i]), &dy, " ");
            i += parse_literal(&(inp[i]), " from ");
            i += parse(&(inp[i]), &ref, "\n");

            info = create_relative_location_desc(ref, dx, dy);

            if (verbose) printf("Location %s: Relative(%d, %d) from %s\n", loc, dx, dy, ref);
        }
        i += parse_literal(&(inp[i]), "\n");

        hashmap_set(locations, loc, info);
        free(loc);

        line_num++;
    }
    return locations;
}

struct QueueLinkedList {
    char *val;
    struct QueueLinkedList *next;
};

typedef struct QueueLinkedList
QNode;

typedef
struct Queue {
    QNode *first_node;
    QNode *last_node;
} Queue;

Queue new_queue() {
    Queue *queue = malloc(sizeof(Queue));
    return *queue;
}

void free_queue(Queue queue) {
    QNode *node = queue.first_node;
    while (node) {
        QNode *next = node->next;
        free(node);
        node = next;
    }
}

void add_to_queue(Queue *queue, char *val) {
    QNode *new_node = malloc(sizeof(QNode));
    new_node->val = val;
    if (queue->first_node == NULL) {
        assert(queue->last_node == NULL);
        queue->first_node = queue->last_node = new_node;
    } else {
        assert(queue->last_node != NULL);
        queue->last_node->next = new_node;
        queue->last_node = queue->last_node->next;
    }
}

char *pop_from_queue(Queue *queue) {
    if (queue->first_node == NULL) {
        assert(queue->last_node == NULL);
        return NULL;
    }
    assert(queue->last_node != NULL);
    char *val = queue->first_node->val;
    QNode *next = queue->first_node->next;
    free(queue->first_node);
    queue->first_node = next;
    if (queue->first_node == NULL)
        queue->last_node = NULL;
    return val;
}

void test_queue() {
    Queue queue = new_queue();
    add_to_queue(&queue, "A");
    add_to_queue(&queue, "B");
    add_to_queue(&queue, "C");
    char *key;
    while ((key = pop_from_queue(&queue))) {
        printf("key: %s\n", key);
    }
    free_queue(queue);
}

void resolve(HashMap locations, bool verbose) {
    Queue queue = new_queue();
    HNode *node;
    for (int i = 0; i < HASHMAP_SIZE; i++) {
        node = locations[i];
        while (node != NULL) {
            char *key = node->key;
            char *val = node->val->val;
            switch (node->val->type) {
                case (COORDS):
                    // ready to process key
                    add_to_queue(&queue, key);
                    break;
                default:
                    break;
            }
            node = node->next;
        }
    }

    char *key;
    while ((key = pop_from_queue(&queue))) {
        LocationDescription *info = hashmap_get(locations, key);
        switch (info->type) {
            case (EXTRAP):
            case (COORDS):
                break;
            case (INTERM):
                {
                    Intermediate *interm = (Intermediate *)info->val;
                    LocationDescription *ref1 = hashmap_get(locations, interm->a);
                    LocationDescription *ref2 = hashmap_get(locations, interm->b);
                    if (ref1 == NULL || ref2 == NULL || ref1->type != COORDS || ref2->type != COORDS) {
                        add_to_queue(&queue, key);
                        continue;
                    }
                    Coordinates *ocoords1 = (Coordinates *)(ref1->val);
                    Coordinates *ocoords2 = (Coordinates *)(ref2->val);
                    Coordinates *coords = malloc(sizeof(Coordinates));
                    coords->x = (ocoords1->x + ocoords2->x) / 2;
                    coords->y = (ocoords1->y + ocoords2->y) / 2;
                    free(info->val);
                    info->val = (void *)coords;
                    info->type = COORDS;
                }
                break;
            case (RELATIVE):
                {
                    Relative *rel = (Relative *)info->val;
                    LocationDescription *other_loc = hashmap_get(locations, rel->ref);
                    if (other_loc == NULL) {
                        add_to_queue(&queue, key);
                        continue;
                    }
                    Coordinates *other_coords = (Coordinates *)(other_loc->val);
                    Coordinates *coords = malloc(sizeof(Coordinates));
                    coords->x = other_coords->x + rel->dx;
                    coords->y = other_coords->y + rel->dy;
                    free(info->val);
                    info->val = (void *)coords;
                    info->type = COORDS;
                }
                break;
        }

        UNode *unode = hashmap_get(locations, key)->upstream_root;
        while (unode) {
            LocationDescription *uloc = hashmap_get(locations, unode->val);
            int num_deps = 0;
            for (int i = 0; i < 2; i++) {
                if (strcmp(uloc->downstream[i], key) == 0) {
                    strcpy(uloc->downstream[i], "\0");
                } else if (strlen(uloc->downstream[i]) > 0) {
                    num_deps++;
                }
            }
            if (num_deps == 0) {
                if (verbose) printf("  adding %s to queue\n", unode->val);
                add_to_queue(&queue, unode->val);
            }
            unode = unode->next;
        }
    }

    free_queue(queue);
}

char *part1(char *inp, bool verbose) {
    HashMap locations = get_locations(inp, verbose);

    if (verbose) printf("Generated locations\n");

    if (verbose) debug_hashmap(locations);

    HNode *node;
    for (int i = 0; i < HASHMAP_SIZE; i++) {
        node = locations[i];
        while (node != NULL) {
            char *key = node->key;
            char *val = node->val->val;
            switch (node->val->type) {
                case (EXTRAP):
                case (COORDS):
                    break;
                case (INTERM):
                    // key depends on a and b
                    add_upstream(locations, ((Intermediate *)val)->a, key);
                    add_upstream(locations, ((Intermediate *)val)->b, key);
                    break;
                case (RELATIVE):
                    // key depends on val->ref
                    add_upstream(locations, ((Relative *)val)->ref, key);
                    break;
            }

            node = node->next;
        }
    }

    if (verbose) printf("Generated upstreams\n");

    resolve(locations, verbose);

    LocationDescription *info = hashmap_get(locations, "SHOVEL");
    Coordinates *coords = (Coordinates *)info->val;

    char *res = malloc(20);
    sprintf(res, "%d,%d", coords->x, coords->y);

    free_hashmap(locations);

    return res;
}


void resort_coords(HNodeV2 *node) {
    bool verbose = false;
    if (verbose) printf("DEBUG 1000\n");
    // printf("enter resort_coords\n");

    // ensure the first value of node->val is COORDS
    // if there are other values, drop them

    assert(node->desc_count > 0);

    // printf("DEBUG 00\n");

    if (node->val[0]->type == COORDS && node->desc_count == 1) {
        // printf("exit resort_coords\n");
        return;
    }

    if (verbose) printf("DEBUG 1100\n");
    // printf("DEBUG 10\n");
    //
    // printf("node->val[0]->type: %d\n", node->val[0]->type);
    // printf("node->desc_count: %d\n", node->desc_count);

    for (int j = 0; j < node->desc_count; j++) {
        assert(node->val[j]);
    //     // free_location_description(node->val[j]);
    //     // node->desc_count--;
    }

    if (verbose) printf("DEBUG 1200\n");

    if (node->val[0]->type == COORDS && node->desc_count > 1) {
        // printf("node->desc_count: %d\n", node->desc_count);
        for (int j = 1; j < node->desc_count; j++) {
            free_location_description(node->val[j]);
            // node->desc_count--;
        }
        node->desc_count = 1;
        // printf("node->desc_count: %d\n", node->desc_count);
        //
        // printf("DEBUG 15\n");
        node->val = realloc(node->val, sizeof(LocationDescription*));
        assert(node->desc_count == 1);
        assert(node->val);
        // printf("exit resort_coords\n");
        return;
    }

    if (verbose) printf("DEBUG 1300\n");

    // printf("DEBUG 20\n");

    LocationDescription *coords_info;
    // Coordinates *coords;
    int coord_ind;
    for (int j = 1; j < node->desc_count; j++) {
        if(node->val[j]->type == COORDS) {
            coords_info = node->val[j];
            // coords = node->val[j]->val;
            coord_ind = j;
            break;
        }
    }

    if (verbose) printf("DEBUG 1400, node->desc_count: %d\n", node->desc_count);
    // printf("DEBUG 30\n");

    // root cause assumption: node->desc_count not synced up with node->val[]
    assert(coords_info);
    for (int j = 0; j < node->desc_count; j++) {
        if (verbose) printf("DEBUG 1410, j: %d\n", j);
        if (j == coord_ind) {
            if (verbose) printf("DEBUG 1415\n");
            continue;
        }
        assert(node->val[j]);

        // Note: the 'free upstream linked list' block in this function crashes
        free_location_description(node->val[j]); // crashes here
        // node->desc_count--;
    }
    node->desc_count = 1;
    if (verbose) printf("DEBUG 1420\n");
    node->val[0] = coords_info;
    node->val = realloc(node->val, sizeof(LocationDescription*));
    assert(node->val);
    assert(node->val[0]->type == COORDS);
    // printf("exit resort_coords\n");
    if (verbose) printf("DEBUG 1500\n");
}

int resolve_v2(HashMapV2 locations) {
    bool verbose = false;
    if (verbose) printf("DEBUG 100\n");

    {
        HNodeV2 *info = hashmap_get_v2(locations, "X");
        for (int j = 0; j < info->desc_count; j++) {
            assert(info->val[j]);
        }
    }

    if (verbose) printf("DEBUG 200\n");

    HNodeV2 *node;
    int num_unresolved = 0;
    int num_resolved = 0;
    for (int i = 0; i < HASHMAP_SIZE; i++) {
        node = locations[i];
        while (node != NULL) {
            if (verbose) printf("DEBUG 300\n");
            for (int j = 0; j < node->desc_count; j++) {
                assert(node->val[j]);
            }
            if (verbose) printf("DEBUG 310\n");

            if (node->resolved) {
                if (verbose) printf("DEBUG 311\n");
                resort_coords(node); // crashes here
                if (verbose) printf("DEBUG 312\n");
                node = node->next;
                if (verbose) printf("DEBUG continuing\n");
                continue;
            }

            if (verbose) printf("DEBUG 320\n");

            bool resolvable = false;
            for (int j = 0; j < node->desc_count; j++) {
                LocationDescription *info = node->val[j];
                switch (info->type) {
                    case COORDS:
                        printf("Invalid state\n");
                        exit(1);
                        break;
                    case (INTERM):
                        {
                            Intermediate *interm = (Intermediate *)info->val;
                            HNodeV2 *a = hashmap_get_v2(locations, interm->a);
                            HNodeV2 *b = hashmap_get_v2(locations, interm->b);
                            if (a->resolved && b->resolved) {
                                // print_interm(interm);
                                // printf("\n");
                                // printf("  resolvable\n");

                                resort_coords(a);
                                resort_coords(b);
                                Coordinates *acoords = (Coordinates *)(a->val);
                                Coordinates *bcoords = (Coordinates *)(b->val);
                                LocationDescription *new_info = create_coords_location_desc(
                                        (acoords->x + bcoords->x) / 2,
                                        (acoords->y + bcoords->y) / 2);
                                add_row(locations, node->key, new_info);
                                resort_coords(node);
                                node->resolved = true;
                            }
                        }

                        break;
                    case (RELATIVE):
                        {
                            Relative *rel = (Relative *)info->val;
                            HNodeV2 *ref = hashmap_get_v2(locations, rel->ref);
                            if (ref->resolved) {
                                // print_relative(rel);
                                // printf("\n");
                                // printf("  resolvable\n");

                                resort_coords(ref);
                                Coordinates *ocoords = (Coordinates *)(ref->val);
                                LocationDescription *new_info = create_coords_location_desc(
                                        ocoords->x + rel->dx,
                                        ocoords->y + rel->dy);
                                add_row(locations, node->key, new_info);
                                resort_coords(node);
                                node->resolved = true;
                            }
                        }
                        break;
                    case (EXTRAP):
                        {
                            Extrapolation *extrap = (Extrapolation  *)info->val;
                            HNodeV2 *origin = hashmap_get_v2(locations, extrap->origin);
                            HNodeV2 *mid = hashmap_get_v2(locations, extrap->mid);
                            if (origin->resolved && mid->resolved) {
                                // print_extrap(extrap);
                                // printf("\n");
                                // printf("  resolvable\n");

                                resolvable = true;

                                resort_coords(origin);
                                resort_coords(mid);
                                Coordinates *origin_coords = (Coordinates *)(origin->val);
                                Coordinates *mid_coords = (Coordinates *)(mid->val);
                                LocationDescription *new_info = create_coords_location_desc(
                                    2 * mid_coords->x - origin_coords->x,
                                    2 * mid_coords->y - origin_coords->y);
                                add_row(locations, node->key, new_info);
                                resort_coords(node);
                                node->resolved = true;
                            }

                        }
                        break;
                }
                if (node->resolved) {
                    break;
                }
            }
            if (node->resolved) {
                num_resolved++;
                // break;
            } else {
                num_unresolved++;
            }
            node = node->next;
        }
        if (verbose) printf("DEBUG 400\n");
    }
    return num_resolved;
    // printf("num_unresolved: %d\n", num_unresolved);
}

void debug_node_impl(HashMapV2 locations, char *key, int depth, int max_depth) {
// void debug_node_impl(HashMapV2 locations, char *key, int depth, char ignore[10], int max_depth) {
    // if (depth > 2) return;
    if (depth > max_depth) return;
    for (int i = 0; i < depth; i++) printf("  ");
    printf("%s:\n", key);
    HNodeV2 *info = hashmap_get_v2(locations, key);
    // assert(info);
    if (info == NULL) {
        for (int i = 0; i < depth; i++) printf("  ");
        printf("key %s not found\n", key);
        return;
    }
    if (info->resolved) {
        for (int i = 0; i < depth + 1; i++) printf("  ");
        printf("Resolved\n");
    } else {
        for (int i = 0; i < depth + 1; i++) printf("  ");
        printf("Not resolved\n");
    }
    for (int j = 0; j < info->desc_count; j++) {
        for (int i = 0; i < depth + 1; i++) printf("  ");
        debug_location_info(info->val[j]);
        printf("\n");
        {
            LocationDescription *desc = (LocationDescription *)info->val[j];
            switch (desc->type) {
                case INTERM:
                    {
                        Intermediate *interm = (Intermediate *)desc->val;
                        debug_node_v2(locations, interm->a, depth + 2);
                        debug_node_v2(locations, interm->b, depth + 2);
                        // HNodeV2 *a = hashmap_get_v2(locations, interm->a);
                        // HNodeV2 *b = hashmap_get_v2(locations, interm->b);
                        //
                        // for (int i = 0; i < depth + 2; i++) printf("  ");
                        // printf("%s", interm->a);
                        // if (a->resolved) {
                        //     printf(" (resolved)\n");
                        // } else {
                        //     printf(" (not resolved)\n");
                        // }
                        //
                        // for (int i = 0; i < depth + 2; i++) printf("  ");
                        // printf("%s", interm->b);
                        // if (b->resolved) {
                        //     printf(" (resolved)\n");
                        // } else {
                        //     printf(" (not resolved)\n");
                        // }
                        //
                    }
                    break;
                case EXTRAP:
                    {
                        Extrapolation *extrap = (Extrapolation *)desc->val;

                        debug_node_v2(locations, extrap->origin, depth + 2);
                        debug_node_v2(locations, extrap->mid, depth + 2);
                    }
                    break;
                case RELATIVE:
                    {
                        Relative *rel = (Relative *)desc->val;
                        debug_node_v2(locations, rel->ref, depth + 2);

                        // debug_node_impl(locations, rel->ref, depth + 1, max_depth);
                        // if (strcmp(rel->ref, ignore) != 0)
                            // debug_node_impl(locations, rel->ref, depth + 1, key, max_depth);
                    }
                    break;
                default: break;
            }
        }
    }

}

int resolve_equivalent_nodes(HashMapV2 locations, bool verbose) {
    int num_resolved = 0;
    HNodeV2 *node;
    for (int i = 0; i < HASHMAP_SIZE; i++) {
        node = locations[i];
        while (node != NULL) {
            for (int j = 0; j < node->desc_count; j++) {
                if (node->val[j]->type == INTERM || node->val[j]->type == EXTRAP) {
                    for (int k = 0; k < node->desc_count; k++) {
                        if (j == k) continue;
                        if (node->val[j]->type != node->val[k]->type) continue;

                        char eq1[10];
                        char eq2[10];

                        if (node->val[k]->type == INTERM) {
                            Intermediate *node1 = (Intermediate *)(node->val[j]->val);
                            Intermediate *node2 = (Intermediate *)(node->val[k]->val);

                            // equivalent nodes
                            // char eq1[10];
                            // char eq2[10];

                            if (strcmp(node1->a, node2->a) == 0) {
                                assert(strcmp(node1->b, node2->b) != 0);
                                strcpy(eq1, node1->b); 
                                strcpy(eq2, node2->b); 
                            } else if (strcmp(node1->a, node2->b) == 0) {
                                assert(strcmp(node1->b, node2->a) != 0);
                                strcpy(eq1, node1->b); 
                                strcpy(eq2, node2->a); 
                            } else if (strcmp(node1->b, node2->a) == 0) {
                                assert(strcmp(node1->a, node2->b) != 0);
                                strcpy(eq1, node1->a); 
                                strcpy(eq2, node2->b); 
                            } else if (strcmp(node1->b, node2->b) == 0) {
                                assert(strcmp(node1->a, node2->a) != 0);
                                strcpy(eq1, node1->a); 
                                strcpy(eq2, node2->a); 
                            } else {
                                continue;
                            }

                            // HNodeV2 *node_p = hashmap_get_v2(locations, eq1);
                            // HNodeV2 *node_q = hashmap_get_v2(locations, eq2);
                            //
                            //
                            // if (node_p->resolved && node_q->resolved) {
                            //     assert(
                            //             ((Coordinates *)(*node_p->val)->val)->x == ((Coordinates *)(*node_q->val)->val)->x
                            //             && ((Coordinates *)(*node_p->val)->val)->y == ((Coordinates *)(*node_q->val)->val)->y
                            //           );
                            //     continue;
                            // }
                            //
                            // if (node_p->resolved || node_q->resolved) {
                            //
                            //     printf("Nodes %s and %s are equivalent\n", eq1, eq2);
                            //     printf("  Node %s is ", eq1);
                            //     if (node_p->resolved) printf("resolved\n");
                            //     else printf("not resolved\n");
                            //
                            //     printf("  Node %s is ", eq2);
                            //     if (node_q->resolved) printf("resolved\n");
                            //     else printf("not resolved\n");
                            //     printf("\n");
                            //
                            //     if (node_p->resolved) {
                            //         assert((*node_p->val)->type == COORDS);
                            //
                            //         LocationDescription *new_info = create_coords_location_desc(
                            //                 ((Coordinates *)(*node_p->val)->val)->x,
                            //                 ((Coordinates *)(*node_p->val)->val)->y);
                            //         add_row(locations, node_q->key, new_info);
                            //         assert(node_q->resolved);
                            //         resort_coords(node_q);
                            //     } else {
                            //         assert((*node_q->val)->type == COORDS);
                            //
                            //         LocationDescription *new_info = create_coords_location_desc(
                            //                 ((Coordinates *)(*node_q->val)->val)->x,
                            //                 ((Coordinates *)(*node_q->val)->val)->y);
                            //         add_row(locations, node_p->key, new_info);
                            //         assert(node_p->resolved);
                            //         resort_coords(node_p);
                            //     }
                            //     num_resolved++;
                            // }

                        } else if (node->val[k]->type == EXTRAP) {
                            Extrapolation *node1 = (Extrapolation *)(node->val[j]->val);
                            Extrapolation *node2 = (Extrapolation *)(node->val[k]->val);
                            //
                            // equivalent nodes

                            if (strcmp(node1->origin, node2->origin) == 0) {
                                assert(strcmp(node1->mid, node2->mid) != 0);
                                strcpy(eq1, node1->mid); 
                                strcpy(eq2, node2->mid); 
                            } else if (strcmp(node1->origin, node2->mid) == 0) {
                                assert(strcmp(node1->mid, node2->origin) != 0);
                                strcpy(eq1, node1->mid); 
                                strcpy(eq2, node2->origin); 
                            } else if (strcmp(node1->mid, node2->origin) == 0) {
                                assert(strcmp(node1->origin, node2->mid) != 0);
                                strcpy(eq1, node1->origin); 
                                strcpy(eq2, node2->mid); 
                            } else if (strcmp(node1->mid, node2->mid) == 0) {
                                assert(strcmp(node1->origin, node2->origin) != 0);
                                strcpy(eq1, node1->origin); 
                                strcpy(eq2, node2->origin); 
                            } else {
                                continue;
                            }

                            // HNodeV2 *node_p = hashmap_get_v2(locations, eq1);
                            // HNodeV2 *node_q = hashmap_get_v2(locations, eq2);
                        } else {
                            continue;
                        }

                        HNodeV2 *node_p = hashmap_get_v2(locations, eq1);
                        HNodeV2 *node_q = hashmap_get_v2(locations, eq2);


                        if (node_p->resolved && node_q->resolved) {
                            assert(
                                    ((Coordinates *)(*node_p->val)->val)->x == ((Coordinates *)(*node_q->val)->val)->x
                                    && ((Coordinates *)(*node_p->val)->val)->y == ((Coordinates *)(*node_q->val)->val)->y
                                  );
                            continue;
                        }

                        if (node_p->resolved || node_q->resolved) {

                            if (verbose) {
                                printf("Nodes %s and %s are equivalent\n", eq1, eq2);
                                printf("  Node %s is ", eq1);
                                if (node_p->resolved) printf("resolved\n");
                                else printf("not resolved\n");

                                printf("  Node %s is ", eq2);
                                if (node_q->resolved) printf("resolved\n");
                                else printf("not resolved\n");
                                printf("\n");
                            }

                            if (node_p->resolved) {
                                assert((*node_p->val)->type == COORDS);

                                LocationDescription *new_info = create_coords_location_desc(
                                        ((Coordinates *)(*node_p->val)->val)->x,
                                        ((Coordinates *)(*node_p->val)->val)->y);
                                add_row(locations, node_q->key, new_info);
                                assert(node_q->resolved);
                                resort_coords(node_q);
                            } else {
                                assert((*node_q->val)->type == COORDS);

                                LocationDescription *new_info = create_coords_location_desc(
                                        ((Coordinates *)(*node_q->val)->val)->x,
                                        ((Coordinates *)(*node_q->val)->val)->y);
                                add_row(locations, node_p->key, new_info);
                                assert(node_p->resolved);
                                resort_coords(node_p);
                            }
                            num_resolved++;
                        }

                    }
                }
            }

            node = node->next;
        }
    }
    return num_resolved;
}

void debug_node_v2(HashMapV2 locations, char *key, int prefix_len) {
    static char reset[] = "\e[0m";
    static char red[] =   "\e[0;31m";
    static char green[] = "\e[0;32m";
    HNodeV2 *node = hashmap_get_v2(locations, key);
    for (int i = 0; i < prefix_len; i++) printf("  ");
    printf("%s", key);
    if (node->resolved) {
        printf("%s" " (resolved)\n" "%s", green, reset);
    } else {
        printf("%s" " (not resolved)\n" "%s", red, reset);
    }
}

void debug_node(HashMapV2 locations, char *key) {
    // char ignore[10] = "";
    debug_node_impl(locations, key, 0, 2);
    // debug_node_impl(locations, key, 0, ignore, 2);
}

int main() {
    char *sample =
        "A is at 10606,13707\n"
        "B is +17,-161 from A\n"
        "C is -91,+60 from D\n"
        "E is at 10379,13888\n"
        "G is +0,-0 from H\n"
        "SHOVEL is between F and C\n"
        "F is at 9960,13817\n"
        "D is between E and B\n";

    char *contents = read_file("../inputs/day7.txt");
    HashMapV2 locations = get_locations_v2(contents, false);


    int res;
    // while ((res = resolve_v2(locations)) > 0);

    // TODO: go through every point, for any point check:
    //   - if has more than one Intermediate description
    //     - if any two of those descriptions share exactly one other node in common
    //   - if has more than one Extrapolation description
    //     - if any two of those descriptions share exactly one other node in common
    //
    //  next, if any of the nodes pairs obtained from the above analysis contain 

    while (true) {
        int res1 = resolve_v2(locations);
        printf("res1: %d\n", res1);
        int res2 = resolve_equivalent_nodes(locations, false);
        printf("res2: %d\n", res2);

        if (res1 + res2 == 0) break;
    }
    // int num_resolved = resolve_equivalent_nodes(locations);
    // printf("num_resolved: %d\n", num_resolved);
    //
    // while ((res = resolve_v2(locations)) > 0) {
    //     printf("res: %d\n", res);
    // }
    //
    // num_resolved = resolve_equivalent_nodes(locations);
    // printf("num_resolved: %d\n", num_resolved);
    //
    // while ((res = resolve_v2(locations)) > 0) {
    //     printf("res: %d\n", res);
    // }
    //
    // num_resolved = resolve_equivalent_nodes(locations);
    // printf("num_resolved: %d\n", num_resolved);

    HNodeV2 *node = hashmap_get_v2(locations, "X");
    printf("node->resolved: %d\n", node->resolved);

    free(locations);

    // int max_depth = 1;
    debug_node_impl(locations, "X", 0, 1);
    debug_node_impl(locations, "QTCBFF", 0, 1);
    debug_node_impl(locations, "GWSHD", 0, 1);
    debug_node_impl(locations, "J", 0, 1);
    debug_node_impl(locations, "FFFW", 0, 1);
    debug_node_impl(locations, "DFD", 0, 1);
    // debug_node_impl(locations, "QMWGPB", 0, 1);
    // debug_node_impl(locations, "QMWGPB", 0, 1);

    // // debug_node_impl(locations, "HSBWWQ", 0, 1);
    // // debug_node_impl(locations, "RHCW", 0, 1);
    // debug_node_impl(locations, "THKPGV", 0, 1);
    debug_node_impl(locations, "TJF", 0, 1);
    // debug_node_impl(locations, "NRJCQJ", 0, 1);
    // debug_node_impl(locations, "PTMPDF", 0, 1);
    debug_node_impl(locations, "KFVGW", 0, 1);
    // debug_node_impl(locations, "PSNWNT", 0, 1);
    debug_node_impl(locations, "BV", 0, 1);
    // debug_node_impl(locations, "QWJJ", 0, 1);
    // debug_node_impl(locations, "PVGP", 0, 1);
    // debug_node_impl(locations, "GWBSCT", 0, 1);
    // debug_node_impl(locations, "MMR", 0, 1);


    // printf("res: %d\n", res);

    // for (int i = 0; i < 10; i++) {
    //     resolve_v2(locations);
    // }

    // free(contents);

    // for (int i = 0; i < 10; i++) {
    //     resolve_v2(locations);
    // }

    // int max_depth = 1;
    // debug_node_impl(locations, "X", 0, "", max_depth);

    // HNodeV2 *new_node = malloc(sizeof(HNodeV2));
    // // new_node->key = key;
    // new_node->resolved = false;
    // new_node->desc_count = 0;
    // new_node->val = malloc(0);
    //
    // // LocationDescription **arr = malloc(0);
    // // int arr_size = 0;
    //
    // LocationDescription **tmp = realloc(new_node->val, (new_node->desc_count + 1) * sizeof(LocationDescription*));
    // // LocationDescription **tmp = realloc(arr, (arr_size + 1) * sizeof(LocationDescription*));
    // if (tmp) {
    //     new_node->val[new_node->desc_count] = malloc(sizeof(LocationDescription));
    //     new_node->val[new_node->desc_count]->type = 2;
    //     // arr[arr_size] = malloc(sizeof(LocationDescription));
    //     // arr[arr_size]->type = 2;
    //
    //     new_node->desc_count++;
    //     // arr_size++;
    // }
    //
    // printf("arr_size: %d\n", new_node->desc_count);
    // // printf("arr_size: %d\n", arr_size);
    // // arr[arr_size-1]->type
    // printf("%d\n", new_node->val[new_node->desc_count-1]->type);
    // // printf("arr[arr_size-1]->type: %d\n", arr[arr_size-1]->type);
    //
    // return 0;

    // char *res = part1(sample, false);
    // assert(strcmp(res, "10185,13797") == 0);
    // free(res);

    // char *contents = read_file("../inputs/day7.txt");
    // // res = part1(contents, false);
    // // free(contents);
    // // printf("Part 1: %s\n", res);
    // // free(res);
    //
    // // contents = read_file("../inputs/day7.txt");
    //
    // // return 0;
    // //
    // HashMapV2 locations = get_locations_v2(contents, false);
    //
    //
    // for (int i = 0; i < 10; i++) {
    //     resolve_v2(locations);
    // }
    //
    //
    // int max_depth = 1;
    // debug_node_impl(locations, "X", 0, "", max_depth);
    // debug_node(locations, "X");

//     {
//         // HNodeV2 *info = hashmap_get_v2(locations, "X");
//         char *key = "X";
//         printf("%s:\n", key);
//         HNodeV2 *info = hashmap_get_v2(locations, key);
//         printf("info->resolved: %d\n", info->resolved);
//         printf("info->desc_count: %d\n", info->desc_count);
//         debug_location_info(info->val[0]);
//         printf("\n");
//     }
//
//     {
// // Between QTCBFF and GWSHD---
//         char *key = "QTCBFF";
//         printf("  %s:\n", key);
//         HNodeV2 *info = hashmap_get_v2(locations, key);
//         printf("    info->resolved: %d\n", info->resolved);
//         printf("    info->desc_count: %d\n", info->desc_count);
//         // printf("    ");
//         // debug_location_info(info->val[0]);
//         for (int j = 0; j < info->desc_count; j++) {
//             printf("    ");
//             debug_location_info(info->val[j]);
//             printf("\n");
//         }
//         printf("\n");
//     }
//
//     {
//         char *key = "J";
//         printf("    %s:\n", key);
//         HNodeV2 *info = hashmap_get_v2(locations, key);
//         printf("    info->resolved: %d\n", info->resolved);
//         printf("    info->desc_count: %d\n", info->desc_count);
//         for (int j = 0; j < info->desc_count; j++) {
//             printf("    ");
//             debug_location_info(info->val[j]);
//             printf("\n");
//         }
//         printf("\n");
//     }
//
//     {
//         char *key = "GWSHD";
//         printf("  %s:\n", key);
//         HNodeV2 *info = hashmap_get_v2(locations, key);
//         printf("  info->resolved: %d\n", info->resolved);
//         printf("  info->desc_count: %d\n", info->desc_count);
//         for (int j = 0; j < info->desc_count; j++) {
//             printf("    ");
//             debug_location_info(info->val[j]);
//             printf("\n");
//         }
//         printf("\n");
//     }
//
//
//
//     // for (int j = 0; j < info->desc_count; j++) {
//     //     // printf("%s\n", ->type);
//     //     // printf("%s\n", info->val[j]->type);
//     // }
//     // debug_location_info(info);
//     // printf("%s\n");
//     // resolve_v2(locations);
//     // node = node->next;
//     printf("---\n");

    // free(contents);

}
