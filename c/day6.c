#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <assert.h>
#include "lib/utils.c"

int add_links_entry(int (**links)[4], int *links_size) {
    (*links_size)++;
    *links = realloc(*links, *links_size * 4 * sizeof(int));
    (*links)[*links_size - 1][0] = -1;
    return 0;
}

int parse_line(char *line, int (**links)[4], int *links_size) {
    char *tok = strtok(strdup(line), "-");
    printf("tok: %s\n", tok);

    tok = strtok(NULL, "\n");
    printf("tok: %s\n", tok);

    return 0;
}

#define HTSIZE 41

typedef struct HashTableLinkedListNode {
    int src;
    int dest_list[4];
    struct HashTableLinkedListNode *next;
} Node;

Node *create_hashset_node(int src) {
    Node *node = malloc(sizeof(Node));
    node->src = src;
    node->next = NULL;
    memset(node->dest_list, 0, sizeof(node->dest_list));
    return node;
}


void copy_hashtable(Node *ht[HTSIZE], Node *copy[HTSIZE]) {
    for (int i = 0; i < HTSIZE; i++) {
        if (ht[i] == NULL) {
            copy[i] = NULL;
            continue;
        }

        Node *orig_node = ht[i];
        copy[i] = create_hashset_node(orig_node->src);
        Node *copy_node = copy[i];

        while (true) {
        // while (orig_node != NULL) {
            for (int j = 0; j < 4; j++)
                copy_node->dest_list[j] = orig_node->dest_list[j];

            orig_node = orig_node->next;
            if (orig_node == NULL) break;
            copy_node->next = create_hashset_node(orig_node->src);
            copy_node = copy_node->next;
        }

    }
}

typedef struct RegularLinkedListNode {
    int val;
    struct RegularLinkedListNode *next;
} RNode;

typedef struct DirectionsHashTableLinkedListNode {
    int id;
    int directions[2];
    struct DirectionsHashTableLinkedListNode *next;
} DNode;

DNode *create_dnode(int id) {
    DNode *node = malloc(sizeof(DNode));
    node->id = id;
    node->directions[0] = 0;
    node->directions[1] = 0;
    return node;
}

int *get_directions(DNode *ht[HTSIZE], int id) {
    int key = id % HTSIZE;
    DNode *node = ht[key];
    if (node == NULL) {
        return NULL;
        // printf("No entry found for id %d, (error code 1)\n", id);
        // exit(1);
    }
    while (node->id != id) {
        if (node->next == NULL) {
            return NULL;
            // printf("No entry found for id %d, (error code 2)\n", id);
            // exit(1);
        }
        node = node->next;
    }

    return node->directions;

}

void add_direction(DNode *ht[HTSIZE], int id, int dir) {
    int key = id % HTSIZE;
    DNode *node = ht[key];
    if (node == NULL) {
        ht[key] = create_dnode(id);
        node = ht[key];
    } else {
        while (node->next != NULL && node->id != id)
            node = node->next;
        if (node->id != id) {
            node->next = create_dnode(id);
            node = node->next;
        }
    }

    if (node->directions[0] == 0) {
        node->directions[0] = dir;
        return;
    }

    if (node->directions[0] == dir) return;

    if (node->directions[1] == 0) {

        if (dir > node->directions[0]) {
            node->directions[1] = dir;
        } else {
            // keep sorted
            node->directions[1] = node->directions[0];
            node->directions[0] = dir;
        }
        return;
    }

    assert(node->directions[1] == dir);

}

int add_link(Node *hashtable_entries[HTSIZE], int src, int dest) {
    int key = src % HTSIZE;
    // 1) entry linked list not yet created
    // 2) entry linked list exists, but no node for 'from'
    // 3) entry linked list exists and node for 'from' exists

    Node *node = hashtable_entries[key];

    if (node == NULL) { // case 1
        hashtable_entries[key] = create_hashset_node(src);
        node = hashtable_entries[key];
    } else {
        while (node->next != NULL && node->src != src)
            node = node->next;

        if (node->src != src) { // case 2
            node->next = create_hashset_node(src);
            node = node->next;
        } // else, case 3
    }

    for (int i = 0; i < 4; i++) {
        if (node->dest_list[i] == 0) {
            node->dest_list[i] = dest;
            break;
        }
    }

    return 0;
}

int *get_links(Node *hashtable_entries[HTSIZE], int src) {
    int key = src % HTSIZE;
    Node *node = hashtable_entries[key];
    if (node == NULL) return NULL;
    while (node->src != src && node->next != NULL) node = node->next;
    if (node->src != src) return NULL;
    return node->dest_list;
}

#define MAX_NUM_LIGHTS 4

int debug_hashtable(Node *ht[HTSIZE]) {
    int ht_size = 0;
    int depth = 0;
    for (int i = 0; i < HTSIZE; i++) {
        Node *node = ht[i];
        int linked_list_length = 0;
        while (node != NULL) {
            ht_size++;
            linked_list_length++;
            node = node->next;
        }
        if (linked_list_length > depth)
            depth = linked_list_length;
    }
    printf("Number of elements: %d\n", ht_size);
    printf("Depth: %d\n", depth);
    return 0;
}

int get_hashtable_size(Node *ht[HTSIZE]) {
    int ht_size = 0;
    // int depth = 0;
    for (int i = 0; i < HTSIZE; i++) {
        Node *node = ht[i];
        // int linked_list_length = 0;
        while (node != NULL) {
            ht_size++;
            // linked_list_length++;
            node = node->next;
        }
        // if (linked_list_length > depth) depth = linked_list_length;
    }
    return ht_size;
    // printf("Number of elements: %d\n", ht_size);
    // printf("Depth: %d\n", depth);
}

int print_hashtable(Node *ht[HTSIZE]) {
    for (int i = 0; i < HTSIZE; i++) {
        Node *node = ht[i];
        while (node != NULL) {
            printf("src: %d, ", node->src);

            int dest_size = 0;

            printf("dest: [ ");
            for (int j = 0; j < 4; j++)
                if (node->dest_list[j] > 0) {
                    printf("%d ", node->dest_list[j]);
                    dest_size++;
                }
            printf("], size: %d\n", dest_size);

            node = node->next;
        }
    }
    return 0;
}

RNode *get_droplist(Node *ht[HTSIZE]) {
    RNode root = (RNode){-1, NULL};
    RNode *to_drop = &root;

    for (int i = 0; i < HTSIZE; i++) {
        Node *node = ht[i];
        while (node != NULL) {
            int dest_size = 0;
            for (int j = 0; j < 4; j++)
                if (node->dest_list[j] > 0)
                    dest_size++;
                else if (node->dest_list[j] == 0)
                    break;

            if (dest_size < 4) {
                to_drop->next = malloc(sizeof(RNode));
                to_drop = to_drop->next;
                to_drop->val = node->src;
                to_drop->next = NULL;
            }
            node = node->next;
        }
    }

    return root.next;
}

int free_linked_list(RNode *node) {
    while (node != NULL) {
        RNode *next = node->next;
        free(node);
        node = next;
    }
    return 0;
}

void print_linked_list(RNode *node) {
    while (node != NULL) {
        printf("%d ", node->val);
        node = node->next;
    }
    printf("\n");
}

int drop_light(Node *ht[HTSIZE], int light) {
    /* drop light from neighbors' links */
    int *neighbors = get_links(ht, light);
    for (int j = 0; j < MAX_NUM_LIGHTS; j++) {
        int nb = neighbors[j];
        if (nb == 0) break;
        int *nb_links = get_links(ht, nb);
        for (int k = 0; k < 4; k++) {
            if (nb_links[k] == 0) break;
            if (nb_links[k] != light) continue;

            /* drop value */
            while (1) {
                if (k == MAX_NUM_LIGHTS - 1) {
                    nb_links[k] = 0;
                    break;
                }

                assert(k < MAX_NUM_LIGHTS - 1);

                if (nb_links[k] == 0) break;

                nb_links[k] = nb_links[k + 1];

                k++;
            }
            break;
        }
    }

    /* drop light form hash table */
    Node *prev = NULL;
    Node *node = ht[light % HTSIZE];
    assert(node != NULL);
    while (node->src != light && node->next != NULL) {
        prev = node;
        node = node->next;
    }
    assert(node->src == light);
    if (prev == NULL)
        ht[light % HTSIZE] = node->next;
    else
        prev->next = node->next;
    free(node);

    return 0;
}

int part1() {
// int main() {
    char *sample = 
        "7-8\n"
        "6-9,8\n"
        "1-4,6\n"
        "5-7,6,2\n"
        "9-2,4\n"
        "3-1\n"
        "8-3\n";

    Node *hashtable_entries[HTSIZE] = {0};

    char *tok = strdup(sample);
    int src;
    char *rest;

    tok = strtok(tok, "-");
    while (tok != NULL) {
        src = atoi(tok);
        rest = strtok(NULL, "\n");
        while((tok = strtok_r(rest, ",", &rest)) != NULL) {
            int dest = atoi(tok);
            add_link(hashtable_entries, src, dest);
            add_link(hashtable_entries, dest, src);
        }

        tok = strtok(NULL, "-");
    }

    print_hashtable(hashtable_entries);

    RNode *drop_node = get_droplist(hashtable_entries);
    while (drop_node != NULL) {
        printf("dropping %d\n", drop_node->val);
        drop_light(hashtable_entries, drop_node->val);
        drop_node = drop_node->next;
    }
    printf("\n");

    // free droplist
    free_linked_list(drop_node);
    // while (drop_node != NULL) {
    //     RNode *next = drop_node->next;
    //     free(drop_node);
    //     drop_node = next;
    // }

    print_hashtable(hashtable_entries);

    // free nodes
    for (int i = 0; i < HTSIZE; i++) {
        Node *node = hashtable_entries[i];
        while (node != NULL) {
            Node *next = node->next;
            free(node);
            node = next;
        }
    }

    char *contents = malloc(1);
    contents = read_file("../inputs/day6.txt", contents);
    // tok = strtok(contents, "\n");
    // printf("tok: %s\n", tok);

    Node *ht2[HTSIZE] = {0};

    tok = strdup(contents);
    // int src;
    // char *rest;

    tok = strtok(tok, "-");
    while (tok != NULL) {
        int src = atoi(tok);
        char *rest = strtok(NULL, "\n");
        while((tok = strtok_r(rest, ",", &rest)) != NULL) {
            int dest = atoi(tok);
            add_link(ht2, src, dest);
            add_link(ht2, dest, src);
        }

        tok = strtok(NULL, "-");
    }

    // print_hashtable(ht2);

    debug_hashtable(ht2);

    // int ht_size = 0;
    // for (int i = 0; i < HTSIZE; i++) {
    //     Node *node = ht2[i];
    //     while (node != NULL) {
    //         ht_size++;
    //         node = node->next;
    //     }
    // }
    // printf("ht_size: %d\n", ht_size);

    RNode *drop_node2 = get_droplist(ht2);
    int droplistsize = 0;
    while (drop_node2 != NULL) {
        // printf("dropping %d\n", drop_node2->val);
        drop_light(ht2, drop_node2->val);
        drop_node2 = drop_node2->next;
        droplistsize++;
    }
    // printf("\n");
    printf("droplistsize: %d\n", droplistsize);

    free_linked_list(drop_node2);

    int ht2_size = get_hashtable_size(ht2);

    while (ht2_size > 1) {
    // for (int i = 0; i < 30; i++) {
        debug_hashtable(ht2);
        drop_node2 = get_droplist(ht2);
        droplistsize = 0;
        while (drop_node2 != NULL) {
            drop_light(ht2, drop_node2->val);
            drop_node2 = drop_node2->next;
            droplistsize++;
        }
        printf("droplistsize: %d\n", droplistsize);

        free_linked_list(drop_node2);
        ht2_size = get_hashtable_size(ht2);
    }
    print_hashtable(ht2);
    return 0;
}

RNode *get_neighbors_list(Node *ht[HTSIZE], int light) {
    RNode root = (RNode){-1, NULL};
    RNode *node = &root;
    int *neighbors = get_links(ht, light);
    if (neighbors == NULL) return NULL;
    for (int j = 0; j < MAX_NUM_LIGHTS; j++) {
        int nb = neighbors[j];
        if (nb == 0) break;
        node->next = malloc(sizeof(RNode));
        node = node->next;
        node->val = nb;
        node->next = NULL;
    }
    return root.next;
}

// takes a linked list
RNode *get_neighbors_list_v2(Node *ht[HTSIZE], RNode *lights, DNode *dirht[HTSIZE], bool propagate_direction) {
    RNode root = (RNode){0};
    RNode *next_lights = &root;
    RNode *node = lights;
    while (node != NULL) {
        RNode *neighbors = get_neighbors_list(ht, node->val);
        // Note: if neighbors is NULL, node is a duplicate that was already dropped
        if (neighbors != NULL) {
            drop_light(ht, node->val);
            next_lights->next = neighbors;
            while (next_lights->next != NULL) {
                next_lights = next_lights->next;
                // printf("node: %d\n", next_lights->val);
                // node ->> next_lights
                // add_direction(dirht, next_lights->val, next_lights->val);
                // } else {
                if (propagate_direction) {
                    // printf("DEBUG\n");
                    // printf("  node->val: %d\n", node->val);
                    int *dirs = get_directions(dirht, node->val); // TODO
                    for (int i = 0; i < 2; i++) {
                        // printf("dirs[i]: %d\n", dirs[i]);
                        if (dirs[i] != 0)
                            add_direction(dirht, next_lights->val, dirs[i]);
                    }
                }
                // add_direction(dirht, node->val, node->val);

            }
        }
        node = node->next;
    }
    return root.next;
}

int coord_distance(int dx1, int dy1, int dx2, int dy2) {
    printf("abs(%d - %d): %d\n\n", dx1, dx2, abs(dx1 - dx2));
    return abs(dx1 - dx2) + abs(dy1 - dy2);
}


// step outwards from light 1 until you hit a node with exactly one direction signature
int find_cardinal_line(Node *ht[HTSIZE], DNode *dirht[HTSIZE], int start_val) {
    RNode *lights = malloc(sizeof(RNode));
    lights->next = NULL;
    lights->val = 1;

    int num_steps = 0;
    while (true) {
        RNode *next_lights = get_neighbors_list_v2(ht, lights, dirht, false);
        RNode *light = next_lights;
        num_steps++;
        while (light != NULL) {
            int *dirs = get_directions(dirht, light->val);
            int num_dirs = 0;
            if (dirs != NULL) {
                if (dirs[0] != 0) num_dirs++;
                if (dirs[1] != 0) num_dirs++;
            }
            if (num_dirs == 1) {
                free(lights);
                free(next_lights);
                return num_steps;
            }
            light = light->next;
        }
        free(lights);
        lights = next_lights;
    }
}

int try(int x, int y, int distance_two) {
    if (coord_distance(x, y, 29, 59) == distance_two) {
        printf("x: %d\n", x);
        printf("y: %d\n", y);
        printf("===\n");
    }
}

int main() {
    char *contents = malloc(1);
    contents = read_file("../inputs/day6.txt", contents);

    Node *ht_original[HTSIZE] = {0};

    char *tok = strtok(strdup(contents), "-");
    while (tok != NULL) {
        int src = atoi(tok);
        char *rest = strtok(NULL, "\n");
        while((tok = strtok_r(rest, ",", &rest)) != NULL) {
            int dest = atoi(tok);
            add_link(ht_original, src, dest);
            add_link(ht_original, dest, src);
        }
        tok = strtok(NULL, "-");
    }

    Node *ht[HTSIZE] = {0};
    copy_hashtable(ht_original, ht);

    // Node *ht[HTSIZE] = {0};
    //
    // char *tok = strtok(strdup(contents), "-");
    // while (tok != NULL) {
    //     int src = atoi(tok);
    //     char *rest = strtok(NULL, "\n");
    //     while((tok = strtok_r(rest, ",", &rest)) != NULL) {
    //         int dest = atoi(tok);
    //         add_link(ht, src, dest);
    //         add_link(ht, dest, src);
    //     }
    //     tok = strtok(NULL, "-");
    // }

    DNode *dirht[HTSIZE] = {0};

    RNode *lights = malloc(sizeof(RNode));
    lights->next = NULL;
    lights->val = 2026;

    add_direction(dirht, lights->val, 0);

    RNode *next_lights;

    next_lights = get_neighbors_list_v2(ht, lights, dirht, false);

    // set initial lights
    RNode *light = next_lights;
    while (light != NULL) {
        add_direction(dirht, light->val, light->val);
        light = light->next;
    }

    free_linked_list(lights);
    lights = next_lights;
    int num_steps = 1;

    int distance_one = 0; // num_steps to light 1
    int distance_two = 0; // num_steps to light 2
    while (true) {
        next_lights = get_neighbors_list_v2(ht, lights, dirht, true);
        free_linked_list(lights);
        lights = next_lights;
        num_steps++;

        RNode *node = lights;
        while (node != NULL) {
            if (distance_one == 0 && node->val == 1)
                distance_one = num_steps;
            if (distance_two == 0 && node->val == 2)
                distance_two = num_steps;
            node = node->next;
        }
        if (distance_one != 0 && distance_two != 0) break;
    }
    // printf("num_steps: %d\n", num_steps);
    int *dirs = get_directions(dirht, 1);
    printf("dirs: [%d, %d]\n", dirs[0], dirs[1]);

    printf("distance_two: %d\n", distance_two);


    free(lights);

    // TODO: free ht

    // Node *ht[HTSIZE] = {0};
    copy_hashtable(ht_original, ht);

    int c = find_cardinal_line(ht, dirht, 1);
    printf("c %d\n", c);

    int d = distance_one - c;
    int x = 47;
    int y = 30;
    try(x + d, y + c, distance_two);
    try(x - d, y + c, distance_two);
    try(x - d, y - c, distance_two);
    try(x + d, y - c, distance_two);
    try(x + c, y + d, distance_two);
    try(x - c, y + d, distance_two);
    try(x - c, y - d, distance_two);

    return 0;
}
