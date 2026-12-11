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

Number copy_number(Number n) {
    printf("Copying number: ");
    print_number(n);
    Digit *orig_curr = n.first_digit;

    printf("Creating new digit with value %d\n", orig_curr->val);
    Digit *new_curr = new_digit(orig_curr->val);
    printf("Created new digit\n");
    Digit *first_digit = new_curr;

    while ((orig_curr = orig_curr->next)) {
        new_curr = new_curr->next = new_digit(orig_curr->val);
    }

    return (Number){ .first_digit = first_digit, .neg = n.neg };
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

void part1(char *inp, bool verbose) {
    int i = 0;

    Number n = new_number(2026);
    Number *acc = &n;
    // Number next_acc;
    // int acc = 2026;
    int line_num = 0;
    while (inp[i] != '\0') {

        if (verbose) printf("line_num: %d\n", line_num);

        printf("parsing literal\n");
        i += parse_literal(&(inp[i]), "acc = ");
        printf("parsed literal\n");

        printf("Copying acc...\n");
        printf("Copying acc: ");
        print_number(*acc);

        Number next_acc = copy_number(*acc);
        printf("Next acc: ");
        print_number(next_acc);
        Number addend;

        // int next_acc, x;
        int x;
        // addend = new_number(x);
        printf("before\n");
        printf("acc: ");
        print_number(*acc);

        printf("next_acc: ");
        print_number(next_acc);
        // 'acc + <num>' or '<num> - acc'
        if (inp[i] == 'a') {
            i += parse_literal(&(inp[i]), "acc + ");
            i += parse_number_v2(&(inp[i]), &x, " \n");
            if (x > 0)
                if (verbose) printf("  Operation: acc + %d\n", x);
            else
                if (verbose) printf("  Operation: acc - %d\n", -x);

            addend = new_number(x);

            printf("next_acc = ");
            print_number_v2(*acc);
            printf(" + ");
            print_number_v2(addend);
            printf("\n");
            // printf("next_acc = acc + x\n");
            // next_acc = acc + x;
            // addend = new_number(x);
            // add_mut(next_acc, addend);

        } else {
            i += parse_number_v2(&(inp[i]), &x, " ");
            i++;
            i += parse_literal(&(inp[i]), "- acc");
            if (verbose) printf("  Operation: %d - acc\n", x);

            addend = new_number(x);

            printf("next_acc = ");
            print_number_v2(addend);
            printf(" - ");
            print_number_v2(*acc);
            printf("\n");

            // next_acc = x - acc;
            // printf("next_acc = acc + x\n");
            // printf("x - acc\n");
            next_acc.neg = !next_acc.neg;
        }

        // addend = new_number(x);
        // printf("next_acc: ");
        // print_number(next_acc);
        // printf("x: ");
        // print_number(addend);
        add_mut(&next_acc, &addend);

        printf("after\n");
        printf("acc: ");
        print_number(*acc);

        // printf("next_acc: ");
        // print_number(next_acc);
        printf("next_acc: ");
        print_number(next_acc);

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

            int ref;
            i += parse_number_v2(&(inp[i]), &ref, " \n");

            if (verbose) printf("  Condition: acc %c %d\n", cmp, ref);

            Number ref_num = new_number(ref);

            if (cmp == '>') {
                // printf("Condition: \n");
                //     if (!(acc > ref)) pass = false;
                if (compare_numbers(*acc, ref_num) != 1) pass = false;
            } else {
            //     if (!(acc < ref)) pass = false;
                if (compare_numbers(*acc, ref_num) != -1) pass = false;
            }

            free_number(ref_num);

        }

        // printf("pass: %d\n", pass);

        printf("acc: ");
        print_number(*acc);

        Number *to_free = &next_acc;
        if (pass) {
            printf("pass\n");
            to_free = acc;
            acc = &next_acc;

            printf("to free: ");
            print_number(*to_free);

            printf("acc: ");
            print_number(*acc);

            printf("next_acc: ");
            print_number(next_acc);

        } else {
            printf("fail\n");
        }

        printf("acc: ");
        print_number(*acc);

        printf("Freeing: ");
        print_number(*to_free);
        free_number(*to_free);
        printf("Freed (1)\n");
        printf("\n");

        // if (verbose) printf("acc: %d\n", acc);

        assert(inp[i] == '\n');
        i++;
        if (verbose) printf("\n");
        line_num++;
    }

    print_number(*acc);
    free_number(*acc);
    // return acc;
}

// Number *foo() {
//     Number num = new_number(1);
//     return &num;
// }

int main() {
    assert(getsize_v2("48\n", " \n") == 2);
    assert(getsize_v2("48 ", " \n") == 2);

    test_subtraction();


    Number n = new_number(2026);
    Number *acc = &n;
    // Number a = new_number(1538);
    // Number *aptr = &a;

    for (int i = 0; i < 2; i++) {
        // Number b = copy_number(a);
        Number next_acc = copy_number(*acc);

        Number addend = new_number(11);
        add_mut(&next_acc, &addend);

        printf("acc: ");
        print_number(*acc);

        printf("next_acc: ");
        print_number(next_acc);

        // Number *to_free = acc;
        free_number(*acc);
        acc = &next_acc;
        // printf("a: ");
        // print_number(a);
        // printf("b: ");
        // print_number(b);
        //
        // Number *to_free = aptr;
        // aptr = &b;
        // free_number(*to_free);
    }
    // free_number(*aptr);

    // printf("a: ");
    // print_number(*aptr);
    return 0;

    // // TODO: test with Number:
    // // next_acc = 1538 - 2026
    // Number b = new_number(2026);
    // b.neg = !b.neg;
    // add_mut(&b, &a);
    // // subtract_mut(&target, &num);
    // print_number(b);
    // return 0;

            // print_number_v2(acc);

    // Number n = new_number(1234);
    // Number n = new_number(1234);
    // int a = -1;
    // int b = -17;
    // printf("%d\n", compare_numbers(new_number(a), new_number(b)));
    // printf("%d\n", compare_numbers(new_number(b), new_number(a)));
    // Number *num = foo();
    // free_number(*num);

    // Number num = new_number(1);
    // Number *acc = &num;
    //
    // Number new_num = new_number(2);
    // acc = &new_num;
    // free_number(num);
    //
    // free_number(*acc);

    // free_number(num);

    // return 0;



    // char *test = "hello world";
    // parse_literal(test, "help");
    //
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

    // assert(part1(sample, false) == 3545);
    part1(sample, true);

    // char *contents = read_file("../inputs/day11.txt");
    // printf("%d\n", part1(contents, true));
    // free(contents);
    // assert(part1(sample, true) == 3545);
}
