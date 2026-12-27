#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include "lib/number-v2.c"
#include "lib/parser-v1.c"
#include "lib/read-v1.c"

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
    {
        assert(strcmp(part1(sample, false), "3545") == 0);
        char *contents = read_file("../inputs/day11.txt");
        printf("Part 1: %s\n", part1(contents, false));
        free(contents);
    }

    return 0;
}
