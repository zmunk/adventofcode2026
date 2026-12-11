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

void part1(char *inp, bool verbose) {
    int i = 0;

    Number n = new_number(2026);
    Number *acc = &n;
    // Number next_acc;
    // int acc = 2026;
    int line_num = 0;
    while (inp[i] != '\0') {

        if (verbose) printf("line_num: %d\n", line_num);

        i += parse_literal(&(inp[i]), "acc = ");

        Number *next_acc = copy_number(*acc);
        Number addend;

        int x;

        // 'acc + <num>' or '<num> - acc'
        if (inp[i] == 'a') {
            i += parse_literal(&(inp[i]), "acc + ");
            i += parse_number_v2(&(inp[i]), &x, " \n");
            if (x > 0) {
                if (verbose) printf("  Operation: acc + %d\n", x);
            } else {
                if (verbose) printf("  Operation: acc - %d\n", -x);
            }


        } else {
            i += parse_number_v2(&(inp[i]), &x, " ");
            i++;
            i += parse_literal(&(inp[i]), "- acc");
            if (verbose) printf("  Operation: %d - acc\n", x);

            if (verbose) {
                printf("before flipping: ");
                print_number(*next_acc);
            }
            next_acc->neg = !next_acc->neg;
            if (verbose) {
                printf("after flipping: ");
                print_number(*next_acc);
            }
        }

        addend = new_number(x);

        if (verbose) {
            printf("before adding:\n");
            printf("  next_acc: ");
            print_number(*next_acc);
            printf("  addend: ");
            print_number(addend);
        }
        add_mut(next_acc, &addend);
        if (verbose) {
            printf("after adding:\n");
            printf("  next_acc: ");
            print_number(*next_acc);
            printf("  addend: ");
            print_number(addend);
        }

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
                if (compare_numbers(*acc, ref_num) != 1)
                    pass = false;
            } else {
                if (compare_numbers(*acc, ref_num) != -1)
                    pass = false;
            }

            free_number(ref_num);

        }

        Number *to_free = next_acc;
        if (pass) {
            to_free = acc;
            acc = next_acc;
        }

        if (verbose) {
            printf("acc: ");
            print_number(*acc);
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

// void add_mut_v2(Number *target, Number *num) {
//     if (target->neg && !num->neg) {
//         printf("target < 0 && num > 0\n");
//     }
//     if ((target->neg && !num->neg) || (!target->neg && num->neg)) {
//         // one of target and num is negative, the other is 0 or positive
//         bool flipped = subtract_digits_mut(target->first_digit, num->first_digit);
//         if (flipped) target->neg = !target->neg;
//     } else {
//         add_digits_mut(target->first_digit, num->first_digit, false);
//     }
//     trim_leading_zeros(target->first_digit);
// }
//
// // subtract num from target in place
// // returns true if overflow
// // assumes both numbers are positive
// bool subtract_digits_mut_impl_v2(Digit *target, Digit *num, bool carry, int depth) {
//     assert(target != NULL);
//
//     for (int i = 0; i < depth; i++) printf("  ");
//     printf("target = %d\n", target->val);
//
//     if (num == NULL) {
//         for (int i = 0; i < depth; i++) printf("  ");
//         printf("num = NULL\n");
//     } else {
//         for (int i = 0; i < depth; i++) printf("  ");
//         printf("num = %d\n", num->val);
//     }
//
//     for (int i = 0; i < depth; i++) printf("  ");
//     printf("carry: %d\n", carry);
//
//     if (num == NULL && !carry) {
//         return false;
//     }
//
//     int sum = target->val;
//     if (num != NULL) sum -= num->val;
//     if (carry) sum -= 1;
//
//     for (int i = 0; i < depth; i++) printf("  ");
//     printf("carry: %d\n", carry);
//
//     for (int i = 0; i < depth; i++) printf("  ");
//     printf("sum: %d\n", sum);
//
//     assert(sum >= -10 && sum < 10);
//     carry = sum < 0;
//     if (carry) sum += 10;
//     target->val = sum;
//
//     for (int i = 0; i < depth; i++) printf("  ");
//     printf("carry: %d\n", carry);
//
//     if (num != NULL) num = num->next;
//
//     if (depth == 2) {
//         for (int i = 0; i < depth; i++) printf("  ");
//         printf("exiting early\n");
//         for (int i = 0; i < depth; i++) printf("  ");
//         printf("carry: %d\n", carry);
//         for (int i = 0; i < depth; i++) printf("  ");
//         printf("sum: %d\n", sum);
//         if (num == NULL) {
//             for (int i = 0; i < depth; i++) printf("  ");
//             printf("num = NULL\n");
//         } else {
//             for (int i = 0; i < depth; i++) printf("  ");
//             printf("num != NULL\n");
//         }
//
//         // return true;
//     }
//
//     // if (num == NULL) {
//     //     if (target->next == NULL) {
//     //         assert(carry == 0 || carry == 1);
//     //         return carry;
//     //         // return carry
//     //     } else {
//     //         // go deeper
//     //     }
//     // } else {
//     //     // go deeper
//     // }
//
//     if (num == NULL && target->next == NULL) {
//         assert(carry == 0 || carry == 1);
//         return carry;
//     }
//
//     bool a = subtract_digits_mut_impl_v2(get_next_digit(target), num, carry, depth+1);
//     for (int i = 0; i < depth; i++) printf("  ");
//     printf("received: %d\n", a);
//     return a;
//     // }
    // return carry;
// }

int main() {
    // {
    //     Number a = new_number(58);
    //     Number b = new_number(72);
    //
    //     // subtract_mut(&a, &b);
    //
    //     // bool overflow = subtract_digits_mut_impl(a.first_digit, b.first_digit, false);
    //
    //     bool overflow = subtract_digits_mut_impl_v2(a.first_digit, b.first_digit, false, 0);
    //
    //     printf("overflow: %d\n", overflow);
    //     // if (!overflow) return false;
    //     complement_mut(a.first_digit, false);
    //     a.neg = !a.neg;
    //     // trim_leading_zeros(target);
    //     // return true;
    //
    //     printf("  a: ");
    //     print_number(a);
    //     assert(strcmp(format_number(a), "-14") == 0);
    // }

    test_subtraction();
    test_addition();
    // Number a = parse_number("-7007540803");
    // Number b = new_number(2962);

    // add_mut_v2(&a, &b);
    // assert(strcmp(format_number(a), "-7007537841") == 0);

    // bool flipped = subtract_digits_mut(a.first_digit, b.first_digit);
    // printf("flipped: %d\n", flipped);

    // bool overflow = subtract_digits_mut_impl_v2(a.first_digit, b.first_digit, false, 0);
    // printf("overflow: %d\n", overflow);
    //
    // printf("  a: ");
    // print_number(a);
    //
    // complement_mut(a.first_digit, false);
    // // trim_leading_zeros(target);
    //
    // printf("  a: ");
    // print_number(a);
    //
    // return 0;

    // test_addition();
// before adding:
//   next_acc: -7007540803
//   addend: 2962
// after adding:
//   next_acc: 2992452159
//   addend: 2962
// acc: 2992452159
//
    // // Number a = new_number(-7007540803);
    // char *a_str = "-7007540803";
    // Digit *first_digit = new_digit(a_str[strlen(a_str) - 1] - '0');
    // Digit *dig = first_digit;
    // bool neg = false;
    // for (int i = strlen(a_str) - 2; i >= 0; i--) {
    //     if (a_str[i] == '-') {
    //         neg = true;
    //         break;
    //     } else {
    //         dig->next = new_digit(a_str[i] - '0');
    //         dig = dig->next;
    //     }
    // }
    // Number a = (Number){ .first_digit = first_digit, .neg = neg };

    // dig->next = new_digit(0);
    // dig = dig->next;
    // dig->next = new_digit(8);
    // dig = dig->next;
    // dig->next = new_digit(0);
    // dig = dig->next;
    // dig->next = new_digit(4);
    // dig = dig->next;
    // dig->next = new_digit(5);
    // dig = dig->next;
    // dig->next = new_digit(7);
    // dig = dig->next;
    // dig->next = new_digit(0);
    // dig = dig->next;
    // dig->next = new_digit(0);
    // dig = dig->next;
    // dig->next = new_digit(7);
    // printf("  a: ");
    // print_number(a);

    //
    // Number *aptr = &a;
    // Number b = new_number(2962);
    // add_mut(aptr, &b);
    // printf("  a: ");
    // print_number(*aptr);

    // add_mut(next_acc, &addend);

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

    char *contents = read_file("../inputs/day11.txt");
    part1(contents, true);
    // printf("%d\n", part1(contents, true));
    free(contents);
    // assert(part1(sample, true) == 3545);
}
