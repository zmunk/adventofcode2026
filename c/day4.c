#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>

int find_shortest_inst_len(char *inp) {
    bool verbose = false;
    char *inst = (char*)malloc(0);

    int inst_len = 1;
    while (true) {
        inst = (char*)realloc(inst, inst_len * sizeof(char));
        for (int i = 0; i < inst_len; i++) inst[i] = '*';

        int i = 0;
        bool success = true;
        while (i < strlen(inp)) {
            if (verbose) printf("%c %c\n", inp[i], inst[i % inst_len]);

            if (inp[i] != '?') {
                if (inst[i % inst_len] == '*' && inp[i] != '?') {
                    inst[i % inst_len] = inp[i];
                } else if (inp[i] != '?' && inst[i % inst_len] != inp[i]) {
                    if (verbose) {
                        printf("failed at i = %d, inst_len = %d\n", i, inst_len);
                        printf("inst: ");
                        for (int i = 0; i < inst_len; i++) printf("%c ", inst[i]);
                        printf("\n");
                    }
                    success = false;
                    break;
                }
            }
            i++;
        }

        if (verbose) {
            printf("inst: ");
            for (int i = 0; i < inst_len; i++) printf("%c ", inst[i]);
            printf("\n");
        }

        if (success) {
            break;
        }
        inst_len++;
    }

    free(inst);

    return inst_len;
}

// Note: the output must be freed after use
char *read_file(char filename[], char *contents) {
    FILE* file = fopen(filename, "r");
    char buffer[150];
    contents[0] = '\0';
    while (fgets(buffer, sizeof(buffer), file)) {
        contents = (char*)realloc(contents, strlen(contents) + strlen(buffer) + 1);
        strcat(contents, buffer);
    }
    pclose(file);
    return contents;
}

// Note: the output must be freed after use
char *combined(char *inp) {
    char *comb = (char*)malloc(1);
    comb[0] = '\0';

    char *line = strtok(strdup(inp), "\n");
    while (line != NULL) {
        comb = (char*)realloc(comb, strlen(comb) + strlen(line) + 1);
        strcat(comb, line);
        line = strtok(NULL, "\n");
    }
    return comb;
}

int main() {
    char *sample1 = "rgbrgbrgbr";
    char *sample2 = "?rv";
    char *sample3 = "o??v???y";
    char *sample4 = "??bg?v??";
    char *sample5 = "??b?????";
    char *sample6 = "???";

    assert(find_shortest_inst_len(sample1) == 3);
    assert(find_shortest_inst_len(sample2) == 2);
    assert(find_shortest_inst_len(sample3) == 5);
    assert(find_shortest_inst_len(sample4) == 4);
    assert(find_shortest_inst_len(sample5) == 1);
    assert(find_shortest_inst_len(sample6) == 1);

    char *inp = sample1;

    char *contents = (char*)malloc(1);
    contents = read_file("../inputs/day4.txt", contents);

    int acc = 0;
    char *line = strtok(contents, "\n");
    while (line != NULL) {
        acc += find_shortest_inst_len(line);
        line = strtok(NULL, "\n");
    }

    printf("part1: %d\n", acc);
    free(contents);

    char *sample7_raw =
        "rro??\n"
        "?g\n"
        "?g???\n"
        "??r?????\n"
        "??g?\n"
        "??\n"
        "yy?v?o\n"
        "???v\n"
        "b?g??\n"
        "?y??v?or\n"
        "????r?o\n"
        "??\n"
        "?????\n"
        "?r??v?r\n";

    char *sample7_long = combined(sample7_raw);

    assert(find_shortest_inst_len(sample7_long) == 16);;

    free(sample7_long);

    contents = (char*)malloc(1);
    contents = read_file("../inputs/day4.txt", contents);
    char *inp_long = combined(contents);
    printf("part2: %d\n", find_shortest_inst_len(inp_long));;

    free(contents);
}

// echo day4.c | entr -s 'gcc day4.c -o out/day4 && ./out/day4'
