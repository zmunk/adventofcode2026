#include <stdlib.h>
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
            // node->next = 
        // node = hashtable_entries[key];
        // initialize_hashset_node(node);
        // prev = NULL:
typedef struct RegularLinkedListNode {
    int val;
    struct RegularLinkedListNode *next;
} RNode;

int add_link(Node *hashtable_entries[HTSIZE], int src, int dest) {
    int key = src % HTSIZE;
    // 1) entry linked list not yet created
    // 2) entry linked list exists, but no node for 'from'
    // 3) entry linked list exists and node for 'from' exists

    // Node *prev;
    Node *node = hashtable_entries[key];
    // if (node == NULL) {
    //     hashtable_entries[key] = malloc(sizeof(Node));
    //     node = hashtable_entries[key];
    //     node->next = NULL;
    //     // node->src = 0;
    // }
    //
    // while (node->next != NULL && node->src != src) node = node->next;
    //
    // // if (node->src == src) {
    // // } else {
    // if (node->next == NULL && node->src != src) {
    //     assert(node->next == NULL);
    //     node->next = malloc(sizeof(Node));
    //     node = node->next;
    // }
    // if (node->next == NULL
    //
    // // if (node == NULL || node->src != src)
    // // if (node->src == src)
    //
    // bool new_entry = false;
    // if (node == NULL) {
    //     hashtable_entries[key] = malloc(sizeof(Node));
    //     new_entry = true;
    // }
    // bool entry_exists;

    if (node == NULL) { // case 1
        hashtable_entries[key] = create_hashset_node(src);
            // node->next = 
        node = hashtable_entries[key];
        // initialize_hashset_node(node);
        // prev = NULL:
        // node->src = src;
        // node->next = NULL;
        // memset(node->dest_list, 0, sizeof(node->dest_list));
    } else {
        // node = hashtable_entries[key];

        while (node->next != NULL && node->src != src)
            node = node->next;

        if (node->src != src) { // case 2
            node->next = create_hashset_node(src);
            // node->next = malloc(sizeof(Node));
            node = node->next;
            // initialize_hashset_node(node);
            // node->src = key;
            // node->next = NULL;
            // memset(node->dest_list, 0, sizeof(node->dest_list));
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

int free_droplist(RNode *node) {
    while (node != NULL) {
        RNode *next = node->next;
        free(node);
        node = next;
    }
    return 0;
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

int main() {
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
    free_droplist(drop_node);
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

    free_droplist(drop_node2);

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

        free_droplist(drop_node2);
        ht2_size = get_hashtable_size(ht2);
    }
    print_hashtable(ht2);
}
