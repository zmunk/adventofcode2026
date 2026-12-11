#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include "lib/number-v1.c"
#include "lib/parser-v1.c"
#include "lib/read-v1.c"

char *part1(char *inp, bool verbose) {
    int i = 0;

    Number n = new_number(2026);
    Number *acc = &n;
    int line_num = 0;
    // while (line_num < 12) {
    // for (int j = 0; j <
    while (inp[i] != '\0') {

        if (verbose) printf("line_num: %d\n", line_num);

        i += parse_literal(&(inp[i]), "acc = ");

        Number *next_acc = copy_number(*acc);
        char *addendstr = malloc(0);
        char *operation = malloc(50);

        // 'acc + <num>' or '<num> - acc'
        if (inp[i] == 'a') {
            i += parse_literal(&(inp[i]), "acc + ");
            i += parse(&(inp[i]), &addendstr, " \n");
            sprintf(operation, "%s + %s", fmtnum(*acc), addendstr);

        } else {
            i += parse(&(inp[i]), &addendstr, " ");
            i++;
            i += parse_literal(&(inp[i]), "- acc");
            sprintf(operation, "%s - %s", addendstr, fmtnum(*acc));
            next_acc->neg = !next_acc->neg;
        }

        Number addend = new_number_from_str(addendstr);

        free(addendstr);
        add_mut(next_acc, &addend);
        free_number(addend);

        bool pass = true;
        if (inp[i] != '\n') {
            i += parse_literal(&(inp[i]), " if acc ");

            char cmp = inp[i];
            if (cmp != '>' && cmp != '<') {
                if (verbose) printf("Invalid char after \"if acc\": %c\n", inp[i]);
                exit(1);
            }

            i++;
            i += parse_literal(&(inp[i]), " ");

            char *refstr = malloc(0);
            i += parse(&(inp[i]), &refstr, " \n");
            Number ref = new_number_from_str(refstr);
            int cmp_res = compare_numbers(*acc, ref);

            free_number(ref);

            if (cmp == '>' && cmp_res != 1 || cmp == '<' && cmp_res != -1)
                pass = false;

            if (verbose) {
                printf("  Condition: acc %c %s", cmp, refstr);
                if (pass) {
                    printf(" [pass]");
                } else {
                    printf(" [fail]");
                }
                printf("\n");
            }

            free(refstr);


        }

        if (verbose) {
            if (pass) {
                printf("  Operation: %s\n", operation);
            }
        }
        free(operation);

        Number *to_free = next_acc;
        if (pass) {
            to_free = acc;
            acc = next_acc;
        }

        if (verbose) {
            if (pass) {
                printf("  = ");
                printnln(*acc);
            }
        }

        free_number(*to_free);

        assert(inp[i] == '\n');
        i++;
        if (verbose) printf("\n");
        line_num++;
    }

    char *res = fmtnum(*acc);
    free_number(*acc);
    return res;
}


int main() {
    test_subtraction();
    test_addition();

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
    assert(strcmp(part1(sample, false), "3545") == 0);

    char *contents = read_file("../inputs/day11.txt");
    printf("%s\n", part1(contents, false));
    free(contents);
}
