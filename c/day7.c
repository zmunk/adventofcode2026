#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include "lib/parser-v1.c"
#include "lib/read-v1.c"

enum LocationType { COORDS, INTERM, RELATIVE };

typedef
struct UpstreamLinkedListNode {
    char *val;
    struct UpstreamLinkedListNode *next;
} UNode;

typedef struct LocationInfo {
    enum LocationType type;
    void* val;          // possibly values: Coordinates, Intermediate, Relative
    char downstream[2][10]; // nodes that this node depends on

    // Upstream: nodes that depend on this node
    UNode *upstream_root;
    UNode *upstream;

} LocationInfo;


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
    LocationInfo *val;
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
void free_hashmap_value(LocationInfo *val) {
    switch (val->type) {
        case (COORDS):
            break;
        case (INTERM):
            free(((Intermediate *)(val->val))->a);
            free(((Intermediate *)(val->val))->b);
            break;
        case (RELATIVE):
            free(((Relative *)(val->val))->ref);
            break;
    }

    free(val->val);

    // free upstream linked list
    UNode *node = val->upstream_root;
    while (node) {
        UNode *next = node->next;
        free(node);
        node = next;
    }

    free(val);
}

void free_hashmap(HashMap map) {
    for (int i = 0; i < HASHMAP_SIZE; i++) {
        HNode *node = map[i];
        while (node) {
            HNode *next = node->next;
            free(node->key);
            free_hashmap_value(node->val);
            free(node);
            node = next;
        }
        if (map[i] != NULL) {
        }
    }
    free(map);
}

void hashmap_set(HashMap map, char *key, LocationInfo *val) {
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
        free_hashmap_value(node->val);
        node->val = val;
        return;
    }
    assert(node->next == NULL);
    node->next = new_node;
}

LocationInfo *hashmap_get(HashMap map, char *key) {
    int entry_index = hash(key) % HASHMAP_SIZE;
    HNode *node = map[entry_index];
    while (node != NULL && strcmp(node->key, key) != 0)
        node = node->next;
    if (node == NULL)
        return NULL;
    assert(strcmp(node->key, key) == 0);
    return node->val;
}

void debug_location_info(LocationInfo *val) {
    switch (val->type) {
        case (COORDS):
            print_coords(val->val);
            break;
        case (INTERM):
            print_interm(val->val);
            break;
        case (RELATIVE):
            print_relative(val->val);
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

    LocationInfo *a_info = malloc(sizeof(LocationInfo));
    a_info->type = COORDS;
    Coordinates *coords = malloc(sizeof(Coordinates));
    coords->x = 1;
    coords->y = 3;
    a_info->val = (void *)coords;

    hashmap_set(locations, "A", a_info);

    LocationInfo *a_info_ptr = hashmap_get(locations, "A");
    assert(a_info_ptr->type == COORDS);
    printf("a: (%d, %d)\n",
            ((Coordinates *)(a_info_ptr->val))->x,
            ((Coordinates *)(a_info_ptr->val))->y);

    LocationInfo *val = hashmap_get(locations, "A");
    debug_hashmap(locations);
}

// dep depends on ref
void add_upstream(HashMap map, char *ref, char *dep) {
    LocationInfo *ref_info = hashmap_get(map, ref);
    if (ref_info == NULL) {
        // printf("Location %s not found. Skipping.\n", ref);
        return;
    }

    UNode *new_node = malloc(sizeof(UNode));
    new_node->val = dep;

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

HashMap get_locations(char *inp, bool verbose) {
    HashMap locations = new_hashmap();
    // char *inp = sample;
    int i = 0;
    int line_num = 0;
    while (inp[i] != '\0') {
        char *loc = malloc(0);
        LocationInfo *info = malloc(sizeof(LocationInfo));

        i += parse(&(inp[i]), &loc, " ");
        i += parse_literal(&(inp[i]), " is ");
        if (verbose) printf("loc: %s\n", loc);

        // 'at <x>,<y>\n'
        if (inp[i] == 'a') {
            i += parse_literal(&(inp[i]), "at ");
            int x, y;
            i += parse_int(&(inp[i]), &x, ",");
            i++;
            i += parse_int(&(inp[i]), &y, "\n");

            Coordinates *coords = malloc(sizeof(Coordinates));
            coords->x = x;
            coords->y = y;

            info->type = COORDS;
            info->val = (void *)coords;

            strcpy(info->downstream[0], "\0");
            strcpy(info->downstream[1], "\0");

            if (verbose) printf("Location %s: Coords(%d, %d)\n", loc, x, y);
        }

        // 'between <a> and <b>
        else if (inp[i] == 'b') {
            Intermediate *interm = malloc(sizeof(Intermediate));
            interm->a = malloc(0);
            interm->b = malloc(0);

            i += parse_literal(&(inp[i]), "between ");
            i += parse(&(inp[i]), &interm->a, " ");
            i += parse_literal(&(inp[i]), " and ");
            i += parse(&(inp[i]), &interm->b, "\n");

            info->type = INTERM;
            info->val = (void *)interm;
            strcpy(info->downstream[0], interm->a);
            strcpy(info->downstream[1], interm->b);

            if (verbose) printf("Location %s: Between(%s, %s)\n", loc, interm->a, interm->b);
        }

        // '+/-<x>,+/-<y> from <a>'
        else {
            assert(inp[i] == '+' || inp[i] == '-');

            Relative *rel = malloc(sizeof(Relative));
            rel->ref = malloc(0);

            i += parse_int(&(inp[i]), &rel->dx, ",");
            i++;
            i += parse_int(&(inp[i]), &rel->dy, " ");
            i += parse_literal(&(inp[i]), " from ");
            i += parse(&(inp[i]), &rel->ref, "\n");

            info->type = RELATIVE;
            info->val = (void *)rel;
            strcpy(info->downstream[0], rel->ref);
            strcpy(info->downstream[1], "\0");

            if (verbose) printf("Location %s: Relative(%d, %d) from %s\n", loc, rel->dx, rel->dy, rel->ref);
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

char *part1(char *inp, bool verbose) {
    // queue to process nodes
    // nodes that have no dependencies (downstream)
    // will remove themselves from the dependencies of their upstream
    // if any of their upstream has no more dependencies, add to queue
    Queue queue = new_queue();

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
                case (COORDS):
                    // ready to process key
                    add_to_queue(&queue, key);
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

    // nodes that have no dependencies (downstream)
    // will remove themselves from the dependencies of their upstream
    // if any of their upstream has no more dependencies, add to queue
    char *key;
    while ((key = pop_from_queue(&queue))) {
        if (strcmp(key, "X") == 0) {
            printf("Processing X\n");
        }
        if (verbose) printf("Processing %s", key);

        // {
        //     LocationInfo *info = hashmap_get(locations, key);
        //     if (strcmp(key, "X") == 0) {
        //         printf(" (coords)\n");
        //         printf("  %s: ", key);
        //         print_coords(info->val);
        //         printf("\n");
        //     }
        // }
        LocationInfo *info = hashmap_get(locations, key);
        // bool skip = false;
        switch (info->type) {
            case (COORDS):
                {
                    LocationInfo *info = hashmap_get(locations, key);
                    if (verbose) printf(" (coords)\n");
                    if (verbose) printf("  %s: ", key);
                    if (verbose) print_coords(info->val);
                    if (verbose) printf("\n");

                    // if (strcmp(key, "X") == 0) {
                    //     printf(" (coords)\n");
                    //     printf("  %s: ", key);
                    //     print_coords(info->val);
                    //     printf("\n");
                    // }
                }
                break;
            case (INTERM):
                if (verbose) printf(" (interm)\n");
                {
                    Intermediate *interm = (Intermediate *)info->val;

                    if (verbose) printf("  Calculating:\n");
                    if (verbose) printf("  ");
                    if (verbose) print_interm(interm);
                    if (verbose) printf("\n");

                    LocationInfo *ref1 = hashmap_get(locations, interm->a);
                    LocationInfo *ref2 = hashmap_get(locations, interm->b);

                    if (ref1 == NULL || ref2 == NULL || ref1->type != COORDS || ref2->type != COORDS) {
                        add_to_queue(&queue, key);
                        continue;
                        // skip = true;
                        // break;
                    }
                    assert(ref1 != NULL); // assertion error
                    assert(ref2 != NULL);

                    if (verbose) printf("ref1->type: %d\n", ref1->type);
                    if (verbose) printf("ref2->type: %d\n", ref2->type);

                    assert(ref1->type == COORDS);
                    assert(ref2->type == COORDS);
                    Coordinates *ocoords1 = (Coordinates *)(ref1->val);
                    Coordinates *ocoords2 = (Coordinates *)(ref2->val);

                    if (verbose) printf("  %s: ", interm->a);
                    if (verbose) print_coords(ocoords1);
                    if (verbose) printf("\n");
                    if (verbose) printf("  %s: ", interm->b);
                    if (verbose) print_coords(ocoords2);
                    if (verbose) printf("\n");

                    Coordinates *coords = malloc(sizeof(Coordinates));
                    coords->x = (ocoords1->x + ocoords2->x) / 2;
                    coords->y = (ocoords1->y + ocoords2->y) / 2;

                    free(info->val);

                    info->val = (void *)coords;
                    info->type = COORDS;
                    if (verbose) printf("  ");
                    if (verbose) print_coords(info->val);
                    if (verbose) printf("\n");

                }
                break;
            case (RELATIVE):
                if (verbose) printf(" (relative)\n");
                {
                    Relative *rel = (Relative *)info->val;
                    LocationInfo *other_loc = hashmap_get(locations, rel->ref);

                    if (other_loc == NULL) {
                        add_to_queue(&queue, key);
                        continue;
                    }

                    assert(other_loc != NULL);

                    assert(other_loc->type == COORDS);
                    Coordinates *other_coords = (Coordinates *)(other_loc->val);

                    if (verbose) printf("  Calculating:\n");
                    if (verbose) printf("  ");
                    if (verbose) print_relative(rel);
                    if (verbose) printf("  (%d, %d)\n", other_coords->x, other_coords->y);

                    Coordinates *coords = malloc(sizeof(Coordinates));
                    coords->x = other_coords->x + rel->dx;
                    coords->y = other_coords->y + rel->dy;

                    free(info->val);

                    info->val = (void *)coords;
                    info->type = COORDS;
                    if (verbose) printf("  ");
                    if (verbose) print_coords(info->val);
                    if (verbose) printf("\n");
                }
                break;
        }
        // if (skip) continue;

        UNode *unode;
        if (verbose) {
            printf("  upstream(%s): [", key);
            unode = info->upstream_root;
            while (unode) {
                printf(" %s", unode->val);
                unode = unode->next;
            }
            printf(" ]\n");
        }

        unode = hashmap_get(locations, key)->upstream_root;
        while (unode) {
            // TODO: remove key from each downstream of locations[unode]
            LocationInfo *uloc = hashmap_get(locations, unode->val);
            // printf("  locations[%s].downstream:", unode->val);
            int num_deps = 0;
            for (int i = 0; i < 2; i++) {
                if (strcmp(uloc->downstream[i], key) == 0) {
                    strcpy(uloc->downstream[i], "\0");
                    // break;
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
        if (verbose) printf("\n");
    }


    // {
    //     LocationInfo *info = hashmap_get(locations, "X");
    //     Coordinates *coords = (Coordinates *)info->val;
    //
    //     // char *res = malloc(20);
    //     printf("X: %d,%d\n", coords->x, coords->y);
    // }

    LocationInfo *info = hashmap_get(locations, "SHOVEL");
    Coordinates *coords = (Coordinates *)info->val;

    char *res = malloc(20);
    sprintf(res, "%d,%d", coords->x, coords->y);

    free_hashmap(locations);

    free_queue(queue);

    return res;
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

    char *res_sample = part1(sample, false);
    assert(strcmp(res_sample, "10185,13797") == 0);
    free(res_sample);

    char *contents = read_file("../inputs/day7.txt");
    char *res = part1(contents, false);
    free(contents);

    printf("Part 1: %s\n", res);
    free(res);


}
