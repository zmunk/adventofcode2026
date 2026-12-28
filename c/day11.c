#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include "lib/number-v2.c"
#include "lib/parser-v1.c"
#include "lib/read-v1.c"
#include "lib/hash-v2.c"

// e.g. (ref=4, gt=false) -> if (acc < 4)
struct Condition {
    Number *ref;
    bool gt;
};

void free_condition(struct Condition *condition) {
    free(condition);
}

typedef struct Condition Condition;

// e.g. (constant=-4, inv=true) -> acc = -4 - acc
struct Instruction {
    Number *constant;          // added to input
    bool inv;              // whether to invert input
    struct Condition *condition;  // if not null, applies
};

void free_instruction(struct Instruction *instruction) {
    assert(instruction->constant);
    free_number(instruction->constant);
    if (instruction->condition) {
        free_condition(instruction->condition);
    }
    free(instruction);
}

typedef struct Instruction Instruction;

/**** linked list ****/
struct LinkedListNode {
    struct Instruction *instruction;
    struct LinkedListNode *next;
};

void free_linked_list(struct LinkedListNode *first_node) {
    struct LinkedListNode *node = first_node;
    while(node) {
        struct LinkedListNode *next = node->next;
        free_instruction(node->instruction);
        free(node);
        node = next;
    }
}

struct LinkedListNode *reverse_linked_list(struct LinkedListNode *first_node) {
    struct LinkedListNode *node = first_node;
    struct LinkedListNode *next = node->next;
    if (!next) return node;
    node->next = NULL;
    struct LinkedListNode *next_next = next->next;

    while (true) {
        next->next = node; // point next node at current node

        if (!next_next) break;

        // shift over by one
        node = next;
        next = next_next;
        next_next = next->next;
    }
    return next;
}

typedef struct LinkedListNode LNode;
/*********************/

LNode *parse_instructions(char *inp) {
    LNode *root = malloc(sizeof(LNode));
    *root = (LNode){0};
    LNode *list; // last node
    list = root;

    bool verbose = false;

    int i = 0;
    while (inp[i] != '\0') {
        i += parse_literal(&(inp[i]), "acc = ");
        if (verbose) printf("PARSE 'acc = '\n");

        Instruction *inst = malloc(sizeof(Instruction));
        *inst = (Instruction){0};

        list->next = malloc(sizeof(LNode));
        *list->next = (LNode){ .instruction = inst };

        list = list->next;

        if (inp[i] == 'a') {
            /* Parse: 'acc + <num>' */
            i += parse_literal(&(inp[i]), "acc + ");
            if (verbose) printf("PARSE 'acc + '\n");

            char *addendstr = malloc(0);
            i += parse(&(inp[i]), &addendstr, " \n");
            if (verbose) printf("PARSE '%s'\n", addendstr);
            Number *addend = new_number_from_str(addendstr);
            free(addendstr);

            inst->constant = addend;
            inst->inv = false;

        } else {
            /* Parse: '<num> - acc' */
            char *addendstr = malloc(0);
            i += parse(&(inp[i]), &addendstr, " ");
            if (verbose) printf("PARSE '%s'\n", addendstr);
            Number *addend = new_number_from_str(addendstr);
            free(addendstr);

            i += parse_literal(&(inp[i]), " - acc");
            if (verbose) printf("PARSE ' - acc'\n");

            inst->constant = addend;
            inst->inv = true;
        }

        if (inp[i] != '\n') {
            i += parse_literal(&(inp[i]), " if acc ");
            if (verbose) printf("PARSE ' if acc '\n");

            bool gt;
            if (inp[i] == '>') {
                gt = true;
            } else if (inp[i] == '<') {
                gt = false;
            } else {
                printf("Invalid char after \"if acc\": %c\n", inp[i]);
                exit(1);
            }

            i++;

            i += parse_literal(&(inp[i]), " ");

            char *refstr = malloc(0);
            i += parse(&(inp[i]), &refstr, " \n");
            Number *ref = new_number_from_str(refstr);
            free(refstr);

            inst->condition = malloc(sizeof(Condition));
            *inst->condition = (Condition){ .ref = ref, .gt = gt };
        }

        assert(inp[i] == '\n');
        i++;
    }

    LNode *first_node = root->next;
    free(root);
    return first_node;
}

/* HashSet interface */

typedef HashMap HashSet;
HashSet new_hashset();
void hashset_add(HashSet set, int val);
void free_hashset(HashSet set);

/* HashSet implementation */

HashMap new_hashset() {
    return new_hashmap();
}

void free_dummy(void *ptr) {}

char *create_hashset_key(int n, char *key) {
    sprintf(key, "%d", n);
    return key;

}
void hashset_add(HashMap map, int val) {
    static int flag = 1;
    char key[8];
    hashmap_set(map, create_hashset_key(val, key), (void*)&flag, free_dummy);
}

void free_hashset(HashMap map) {
    free_hashmap(map, free_dummy);
}

/***************************/

void print_instructions_v2(LNode *node) {
    HashSet set = new_hashset();
    hashset_add(set, 2026);
    // TODO: iterate over hashset
    // printf("%d\n", hashset);
    free_hashset(set);

    // int n = 2026;
    Number *n = new_number(2026);

    char *numbuf;

    while (node) {

        printf("---\n");

        numbuf = fmtnum(*n);
        printf("acc = %s\n", numbuf);
        free(numbuf);


        /* normal */
        printf("Original: acc = ");
        if (node->instruction->inv)
            printf("-");
        printf("acc + ");
        printn(*node->instruction->constant);
        if (node->instruction->condition) {
            printf(" if acc");
            if (node->instruction->condition->gt) {
                printf(" > ");
            } else {
                printf(" < ");
            }
            printn(*node->instruction->condition->ref);
        }
        printf("\n");

        /* inverted */

        char *operation = malloc(200);
        Number *operation_result = copy_number(*n);
        char *out = operation;
        if (node->instruction->inv) {

            // acc = -acc + constant
            // invert acc
            operation_result->neg = !operation_result->neg;
            // add constant
            add_mut(operation_result, node->instruction->constant);

            out += sprintf(out, "-acc + ");
            char *n_str = fmtnum(*node->instruction->constant);
            out += sprintf(out, "%s", n_str);
            free(n_str);
        } else {

            // acc = acc - constant
            // subtract constant
            subtract_mut(operation_result, node->instruction->constant);

            out += sprintf(out, "acc + ");
            Number *cnst = copy_number(*node->instruction->constant);
            cnst->neg = !cnst->neg;
            char *n_str = fmtnum(*cnst);
            free_number(cnst);
            out += sprintf(out, "%s", n_str);
            free(n_str);
        }

        printf("Inverted: acc = %s\n", operation);
        if (node->instruction->condition) {

            bool gt = node->instruction->condition->gt;

            int cmp_res = compare_numbers(*operation_result, *node->instruction->condition->ref);

            bool satisfied = (gt && cmp_res == 1) || (!gt && cmp_res == -1);

            static char *green = "\e[32m";
            static char *red = "\e[31m";
            static char *reset =  "\e[0m";

            // printf("cmp_res: %d\n", cmp_res);

            // print: -acc + 4769 = 2743
            char *operation_result_str = fmtnum(*operation_result);
            printf("  %s = %s\n", operation, operation_result_str);
            free(operation_result_str);

            if (satisfied)
                printf("%s", green);
            else
                printf("%s", red);

            // TODO: if satisfied, add operation_result to set

            printf("  Branch 1:");
            printf("  if %s", operation);
            if (gt)
                printf(" > ");
            else
                printf(" < ");
            printn(*node->instruction->condition->ref);

            printf("%s", reset);

            printf("\n");
            printf("    Then: acc = %s", operation);
            printf("\n");

            {
                int cmp_res = compare_numbers(*n, *node->instruction->condition->ref);
                bool satisfied = (gt && cmp_res == 1) || (!gt && cmp_res == -1);
                if (satisfied)
                    printf("%s", green);
                else
                    printf("%s", red);
            }

            // TODO: if satisfied, add n to set

            printf("  Branch 2:");
            printf("  if acc");
            if (gt)
                printf(" > ");
            else
                printf(" < ");
            printn(*node->instruction->condition->ref);

            printf("%s", reset);

            printf("\n");
            printf("    Then: acc = acc");
            break;
        }

        free_number(operation_result);
        free(operation);

        node = node->next;

        printf("\n\n");

        // break;
    }
}

void print_instructions(LNode *node) {
    while (node) {
        printf("acc = ");
        if (node->instruction->inv)
            printf("-");
        printf("acc + ");
        printn(*node->instruction->constant);
        if (node->instruction->condition) {
            printf(" if acc");
            if (node->instruction->condition->gt) {
                printf(" > ");
            } else {
                printf(" < ");
            }
            printn(*node->instruction->condition->ref);
        }
        printf("\n");
        node = node->next;
    }
}

char *part1(char *inp, bool verbose) {
    LNode *node = parse_instructions(inp);
    Number *acc = new_number(2026);

    while (node) {
        bool condition_satisfied = true;
        if (node->instruction->condition) {
            int cmp_res = compare_numbers(*acc, *node->instruction->condition->ref);
            condition_satisfied =
                (node->instruction->condition->gt && cmp_res == 1)
                || (!node->instruction->condition->gt && cmp_res == -1);

        }
        if (condition_satisfied) {
            if (node->instruction->inv)
                acc->neg = !acc->neg;
            add_mut(acc, node->instruction->constant);
        }

        if (verbose)
            printnln(*acc);

        node = node->next;
    }
    free_linked_list(node);

    char *res = fmtnum(*acc);
    free_number(acc);
    return res;
}

int main() {
    test_subtraction();
    test_addition();
    test_multiplication();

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

    // {
    //     LNode *instructions = parse_instructions(sample);
    //     print_instructions(instructions);
    //     free_linked_list(instructions);
    // }

    // {
    //     assert(strcmp(part1(sample, false), "3545") == 0);
    //     char *contents = read_file("../inputs/day11.txt");
    //     printf("Part 1: %s\n", part1(contents, false));
    //     free(contents);
    // }

    // assert(strcmp(part1(sample, false), "3545") == 0);
    LNode *node = parse_instructions(sample);
    node = reverse_linked_list(node);
    print_instructions_v2(node);
    // print_instructions(node);
    free_linked_list(node);


    return 0;
}
