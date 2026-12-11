#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include "lib/day7.c"

// added support for multiple end tokens
int getsize_v2(char *inp, char *end) {
    int i = 0;
    while (true) {
        int j = 0;
        while (end[j]) {
            if (inp[i] == end[j]) return i;
            j++;
        }
        i++;
    }
    return i;
}

// added support for multiple end tokens
int parse_v2(char *inp, char **buf, char *end) {
    int size = getsize_v2(inp, end);
    *buf = realloc(*buf, (size + 1) * sizeof(char));
    (*buf)[size] = '\0';
    for (int i = 0; i < size; i++)
        (*buf)[i] = inp[i];
    return size;
}

// added support for multiple end tokens
int parse_number_v2(char *inp, int *num, char *end) {
    char *buf = malloc(0);
    int ind = parse_v2(inp, &buf, end);
    (*num) = atoi(buf);
    free(buf);
    return ind;
}

int main() {
    assert(getsize_v2("48\n", " \n") == 2);
    assert(getsize_v2("48 ", " \n") == 2);
    // return 0;

    char *sample =
        "acc = acc + 48 if acc < 460\n"
        "acc = 1538 - acc\n"
        "acc = 2109 - acc if acc > 1055\n"
        "acc = acc + 513\n"
        "acc = acc + -8 if acc > 1554\n"
        "acc = 3937 - acc\n"
        "acc = 4773 - acc if acc > 2385\n"
        "acc = acc + 1 if acc > 2380\n"
        "acc = 4765 - acc if acc < 2382\n"
        "acc = acc + -1 if acc < 2384\n"
        "acc = 4769 - acc if acc < 2385\n"
        "acc = acc + -359\n";

    char *inp = sample;
    int i = 0;

    i += parse_literal(&(inp[i]), "acc = ");
    printf("i: %d\n", i);

    // 'acc + <num>' or '<num> - acc'
    if (inp[i] == 'a') {
        i += parse_literal(&(inp[i]), "acc + ");
        // printf("i: %d\n", i);
        int x;
        i += parse_number_v2(&(inp[i]), &x, " \n");
        // i++;
        printf("acc + %d\n", x);
    } else {
        int x;
        i += parse_number(&(inp[i]), &x, ' ');
        i++;
        printf("i: %d\n", i);
        printf("parsed number: %d\n", x);
        i += parse_literal(&(inp[i]), "- acc");
        printf("%d - acc\n", x);
    }

    // '' or 'if acc </> <num>'
    if (inp[i] == '\n') {
        printf("inp[%d] = \'\\n\'\n", i);
    } else {
        printf("inp[%d] != \'\\n\'\n", i);
        // printf("inp[%d] = %c", i, inp[i]);
        i += parse_literal(&(inp[i]), " if acc ");
        printf("i: %d\n", i);
    }

}
