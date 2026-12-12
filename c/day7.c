#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include "lib/parser-v1.c"
// #include "lib/day7.c"


// CoordinatesDescription

enum LocationType { COORDS };

typedef struct LocationInfo {
    enum LocationType type;
    void* val;
} LocationInfo;

typedef struct Coordinates {
    int x;
    int y;
} Coordinates;

unsigned long hash(unsigned char *str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;
    return hash;
}

#define HASHMAP_ENTRIES_LEN 32

typedef
struct HashMap {
    HashMapLinkedListNode entries[HASHMAP_ENTRIES_LEN];
    // size_t size;
} HashMap; // TODO

HashMap new_hashmap() {
    // TODO
}

void hashmap_set(HashMap *map, char *key, LocationInfo val) {
    int entry_index = hash(key) % HASHMAP_ENTRIES_LEN;

    // TODO
}

LocationInfo *hashmap_get(HashMap *map, char key) {
    int entry_index = hash(key) % HASHMAP_ENTRIES_LEN;
    // TODO
}

void debug_hashmap(HashMap *map) {
    // TODO
}

// map A -> Location(A)
// downstream: A -> [B, C]
//    A depends on B and C
// upstream: A -> [D, E]
//    D and E depend on A
// queue
//   added to when a node's downstream is empty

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

    HashMap locations = new_hashmap();

    Coordinates coords = {1, 3};
    LocationInfo a_info = {COORDS, (void *)(&coords)};

    hashmap_set(&locations, "A", a_info);
    LocationInfo *val = hashmap_get(&locations, 'A');
    debug_hashmap(&locations);


    // Coordinates *c = (Coordinates *)(l.desc);
    // printf("l.desc: (%d, %d)\n", c->x, c->y);
    // printf("l.desc->x: %d\n", ((struct Coordinates *)(l.desc))->x);

    printf("---\n");
    return 0;

    char *inp = sample;
    int i = 0;
    while (inp[i] != '\0') {

        char *loc = malloc(0);
        i += parse(&(inp[i]), &loc, " ");
        printf("Location: %s\n", loc);
        free(loc);

        i += parse_literal(&(inp[i]), " is ");

        int desc_size;
        char *desc = malloc(0);
        i += parse(&(inp[i]), &desc, "\n");
        i += parse_literal(&(inp[i]), "\n");

        int j = 0;
        if (desc[0] == 'a') {
            j += parse_literal(&(desc[j]), "at ");

            int x, y;

            j += parse_int(&(desc[j]), &x, ",");
            j++;

            j += parse_int(&(desc[j]), &y, "\0");

            printf("  Coordinates: (%d, %d)\n", x, y);

        } else if (desc[0] == '+' || desc[0] == '-') {
            int dx, dy;

            bool pos = desc[0] == '+';
            j++;

            j += parse_int(&(desc[j]), &dx, ",");
            j++;

            if (!pos) dx *= -1;

            pos = desc[j] == '+';

            if (!pos) assert(desc[j] == '-');
            j++;

            j += parse_int(&(desc[j]), &dy, " ");
            j++;

            if (!pos) dy *= -1;

            printf("  Relative coordinates: (%d, %d)\n", dx, dy);

            j += parse_literal(&(desc[j]), "from ");

            char *ref = malloc(0);
            j += parse(&(desc[j]), &ref, "\0");
            printf("  Reference: %s\n", ref);
            free(ref);

        } else if (desc[0] == 'b') {
            j += parse_literal(&(desc[j]), "between ");
            char *ref1 = malloc(0);
            char *ref2 = malloc(0);

            j += parse(&(desc[j]), &ref1, " ");
            j += parse_literal(&(desc[j]), " and ");
            j += parse(&(desc[j]), &ref2, "\0");

            printf("  Reference 1: %s\n", ref1);
            printf("  Reference 2: %s\n", ref2);

            free(ref1);
            free(ref2);
        } else {
            printf("invalid description: %s\n", desc);
            exit(1);
        }
        free(desc);

    }
}
