#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include "lib/day9.c"
#include "lib/day10.c"

int parse_literal(char *inp, char *literal) {
    int i = 0;
    while (literal[i] != '\0') {
        if (inp[i] != literal[i]) {
            printf("Failed to parse literal\n");
            printf("Expected: '%s'\n", literal);

            char *received = malloc(i + 2);
            received[i + 1] = '\0';
            strncpy(received, inp, i + 1);
            printf("Received: '%s'\n", received);
            free(received);

            exit(1);
        }
        i++;
    }
    return i;
}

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

Number *copy_number(Number n) {
    Digit *src = n.first_digit;
    Digit *new = new_digit(src->val);
    Digit *first_digit = new;

    while ((src = src->next))
        new = new->next = new_digit(src->val);

    Number *new_num = malloc(sizeof(Number));
    *new_num = (Number){ .first_digit = first_digit, .neg = n.neg };
    return new_num;
}

// print without newline
void print_number_v2(Number n) {
    char *s = format_number(n);
    printf("%s", s);
    free(s);
}

// returns 1 if a > b
// returns 0 if a == b
// returns -1 if a < b
int compare_digits(Digit *a, Digit *b) {
    if (a->next && !(b->next)) return 1;
    if (!(a->next) && b->next) return -1;
    int cmp_dig = 0;
    if (a->val > b->val)
        cmp_dig = 1;
    else if (a->val < b->val)
        cmp_dig = -1;

    if (!(a->next) && !(b->next))
        return cmp_dig;

    int cmp_rest = compare_digits(a->next, b->next);
    if (cmp_rest != 0)
        return cmp_rest;
    else
        return cmp_dig;

}

// returns 1 if a > b
// returns 0 if a == b
// returns -1 if a < b
int compare_numbers(Number a, Number b) {
    if (!a.neg && b.neg) return 1;
    if (a.neg && !b.neg) return -1;
    int cmp = compare_digits(a.first_digit, b.first_digit);
    if (a.neg && b.neg) cmp = -cmp;
    return cmp;
}
// 4833611499
void part1(char *inp, bool verbose) {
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
        // Number addend;
        char *addendstr = malloc(0);

        // int x;

        char *operation = malloc(30);

        // 'acc + <num>' or '<num> - acc'
        if (inp[i] == 'a') {
            i += parse_literal(&(inp[i]), "acc + ");
            i += parse_v2(&(inp[i]), &addendstr, " \n");
            // addend = new_number_from_str(addendstr);
            // i += parse_number_v2(&(inp[i]), &x, " \n");
            sprintf(operation, "%s + %s", format_number(*acc), addendstr);
            // if (x > 0) {
            //     if (verbose) printf("  Operation: acc + %d\n", x);
            // } else {
            //     if (verbose) printf("  Operation: acc - %d\n", -x);
            // }


        } else {
            // i += parse_number_v2(&(inp[i]), &x, " ");
            i += parse_v2(&(inp[i]), &addendstr, " ");
            i++;
            i += parse_literal(&(inp[i]), "- acc");
            sprintf(operation, "%s - %s", addendstr, format_number(*acc));
            // sprintf(operation, "%d - acc\n", x);
            // if (verbose) printf("  Operation: %d - acc\n", x);

            // if (verbose) {
            //     printf("before flipping: ");
            //     print_number(*next_acc);
            // }
            next_acc->neg = !next_acc->neg;
            // if (verbose) {
            //     printf("after flipping: ");
            //     print_number(*next_acc);
            // }
        }

        Number addend = new_number_from_str(addendstr);

        free(addendstr);
        // Number addend = new_number(x);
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

            // int ref;
            // i += parse_number_v2(&(inp[i]), &ref, " \n");
            char *refstr = malloc(0);
            i += parse_v2(&(inp[i]), &refstr, " \n");
            // printf("refstr: %s\n", refstr);
            Number ref = new_number_from_str(refstr);

            // Number ref_num = new_number(ref);
            // printf("ref: %s\n", format_number(ref));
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
                print_number(*acc);
            }
        }

        free_number(*to_free);

        assert(inp[i] == '\n');
        i++;
        if (verbose) printf("\n");
        line_num++;
    }

    print_number(*acc);
    free_number(*acc);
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

    // char *inp = sample;
    // // assert(part1(sample, false) == 3545);
    // part1(sample, true);

    char *contents = read_file("../inputs/day11.txt");
    part1(contents, true);
    // printf("%d\n", part1(contents, true));
    free(contents);
    // assert(part1(sample, true) == 3545);
}
