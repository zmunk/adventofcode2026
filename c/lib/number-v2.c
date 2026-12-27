#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <stdbool.h>
#include <string.h>

typedef struct Digit {
    uint8_t val;
    struct Digit *next;
} Digit;

typedef struct Number {
    Digit *first_digit;
    bool neg; // 0 -> positive, 1 -> negative
} Number;


///// initializers /////

Digit *new_digit(int n) {
    assert(n >= 0 && n < 10);
    Digit *node = malloc(sizeof(*node));
    *node = (Digit){.val = n};
    return node;
}

Digit *get_next_digit(Digit *node);

// difference from v1 is that all initialization functions return a pointer

Number *new_number(int n) {
    bool neg = 0;
    if (n < 0) {
        neg = 1;
        n = -n;
    }
    Digit *first_digit = new_digit(n % 10);

    Digit *node = first_digit;

    int rem = n / 10;
    while (rem > 0) {
        Digit *next = get_next_digit(node);
        next->val = rem % 10;

        node = node->next;
        rem /= 10;
    }

    Number *num = malloc(sizeof(Number));
    *num = (Number){ .first_digit = first_digit, .neg = neg };
    return num;
}

// TODO
// Number new_number_from_str(char *s) {
//     int len = strlen(s);
//     Digit *first_digit = new_digit(s[len - 1] - '0');
//     Digit *dig = first_digit;
//     bool neg = false;
//     for (int i = len - 2; i >= 0; i--) {
//         if (s[i] == '-') {
//             neg = true;
//             break;
//         } else {
//             dig->next = new_digit(s[i] - '0');
//             dig = dig->next;
//         }
//     }
//     return (Number){ .first_digit = first_digit, .neg = neg };
// }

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

///// utility functions /////

// if no next node, create node, then return it
Digit *get_next_digit(Digit *node) {
    if (node->next != NULL) return node->next;
    Digit *next = new_digit(0);
    node->next = next;
    return next;
}

void free_number(Number *num) {
    Digit *curr = num->first_digit;
    while (curr != NULL) {
        Digit *next = curr->next;
        free(curr);
        curr = next;
    }
    free(num);
}

///// operations /////

void add_digits_mut(Digit *target, Digit *num, bool carry) {
    assert(target != NULL);
    int sum = target->val;
    if (carry) sum += 1;
    if (num != NULL) sum += num->val;
    assert(sum >= 0 && sum < 20);
    target->val = sum % 10;
    carry = sum >= 10;
    if (num != NULL) num = num->next;
    if (num == NULL && !carry) return;
    add_digits_mut(get_next_digit(target), num, carry);
}

void subtract_mut(Number *target, Number *num);
bool subtract_digits_mut(Digit *target, Digit *num);
void trim_leading_zeros(Digit *num);

void add_mut(Number *target, Number *num) {
    if ((target->neg && !num->neg) || (!target->neg && num->neg)) {
        // one of target and num is negative, the other is 0 or positive
        bool flipped = subtract_digits_mut(target->first_digit, num->first_digit);
        if (flipped) target->neg = !target->neg;
    } else {
        add_digits_mut(target->first_digit, num->first_digit, false);
    }
    trim_leading_zeros(target->first_digit);
}

char *fmtnum(Number n);

void test_addition(void) {
    {
        Number *a = new_number(72);
        Number *b = new_number(58);
        add_mut(a, b);
        assert(strcmp(fmtnum(*a), "130") == 0);
    }

    {
        Number *a = new_number(-72);
        Number *b = new_number(-58);
        add_mut(a, b);
        assert(strcmp(fmtnum(*a), "-130") == 0);
    }

    {
        Number *a = new_number(0);
        Number *b = new_number(-15);
        add_mut(a, b);
        assert(strcmp(fmtnum(*a), "-15") == 0);
    }

    {
        Number *a = new_number(-72);
        Number *b = new_number(58);
        add_mut(a, b);
        assert(strcmp(fmtnum(*a), "-14") == 0);
    }

    // {
    //     Number *a = new_number_from_str("-7007540803");
    //     Number *b = new_number(2962);
    //     add_mut(a, b);
    //     assert(strcmp(fmtnum(*a), "-7007537841") == 0);
    // }
    //
    // {
    //     Number *a = new_number_from_str("-488");
    //     Number *b = new_number_from_str("954353850");
    //     add_mut(a, b);
    //     assert(strcmp(fmtnum(*a), "954353362") == 0);
    // }

}

// subtract num from target in place
// returns true if overflow
// assumes both numbers are positive
bool subtract_digits_mut_impl(Digit *target, Digit *num, bool carry) {
    assert(target != NULL);
    if (num == NULL && !carry) return false;

    int sum = target->val;
    if (num != NULL) sum -= num->val;
    if (carry) sum -= 1;

    assert(sum >= -10 && sum < 10);
    carry = sum < 0;
    if (carry) sum += 10;
    target->val = sum;

    if (num != NULL) num = num->next;

    if (num == NULL && target->next == NULL) {
        assert(carry == 0 || carry == 1);
        return carry;
    }
    return subtract_digits_mut_impl(get_next_digit(target), num, carry);
}

void complement_mut(Digit *num, bool carry);

// returns true if result is negative
bool subtract_digits_mut(Digit *target, Digit *num) {
    bool overflow = subtract_digits_mut_impl(target, num, false);
    if (!overflow) return false;
    complement_mut(target, false);
    trim_leading_zeros(target);
    return true;
}


// e.g. 2 -> 8, 36 -> 64
void complement_mut(Digit *num, bool carry) {
    if (num == NULL) return;
    if (carry) {
        num->val = 9 - num->val;
    } else if (num->val > 0) {
        num->val = 10 - num->val;
        carry = true;
    }
    complement_mut(num->next, carry);
}

void trim_leading_zeros(Digit *num) {
    Digit *node = num;
    Digit *last = NULL;
    while (node != NULL) {
        if (node->val > 0) last = node;
        node = node->next;
    }
    if (last == NULL) {
        num->val = 0;
        num->next = NULL;
    } else {
        last->next = NULL;
    }
}

void subtract_mut(Number *target, Number *num) {
    if ((target->neg && num->neg) || (!target->neg && !num->neg)) {
        bool flipped = subtract_digits_mut(target->first_digit, num->first_digit);
        if (flipped) target->neg = !target->neg;
    } else {
        add_digits_mut(target->first_digit, num->first_digit, false);
    }
    trim_leading_zeros(target->first_digit);
}


void test_subtraction(void) {
    {
        Number *a = new_number(72);
        Number *b = new_number(58);
        subtract_mut(a, b);
        assert(strcmp(fmtnum(*a), "14") == 0);
    }

    {
        Number *a = new_number(58);
        Number *b = new_number(72);
        subtract_mut(a, b);
        assert(strcmp(fmtnum(*a), "-14") == 0);
    }

    {
        Number *a = new_number(-58);
        Number *b = new_number(72);
        subtract_mut(a, b);
        assert(strcmp(fmtnum(*a), "-130") == 0);
    }

    {
        Number *a = new_number(0);
        Number *b = new_number(-73);
        subtract_mut(a, b);
        assert(strcmp(fmtnum(*a), "73") == 0);
    }

    {
        Number *a = new_number(42);
        Number *b = new_number(132);
        subtract_mut(a, b);
        assert(strcmp(fmtnum(*a), "-90") == 0);
    }

    {
        Number *a = new_number(1538);
        Number *b = new_number(1538);
        subtract_mut(a, b);
        assert(strcmp(fmtnum(*a), "0") == 0);

    }
}

// multiple num by scalar and add to dest
// assumed that both dest and num have the same sign
void scale_digits_into(Digit *dest, Digit *num, int scalar, int carry) {
    assert(scalar >= 0);
    if (num == NULL && carry == 0) return;
    int prod = dest->val + carry;
    if (num != NULL) prod += num->val * scalar;

    carry = 0;
    while (prod >= 10) {
        prod -= 10;
        carry += 1;
    }
    while (prod < 0) {
        prod += 10;
        carry -= 1;
    }

    dest->val = prod;
    if (num != NULL) num = num->next;
    if (num == NULL && carry == 0) return;
    scale_digits_into(get_next_digit(dest), num, scalar, carry);
}

void multiply_into(Number *dest, Number *a, Number *b) {
    Digit *dest_dig = dest->first_digit;
    Digit *b_dig = b->first_digit;

    dest->neg = ((a->neg && !b->neg) || (!a->neg && b->neg));

    while (true) {
        scale_digits_into(dest_dig, a->first_digit, b_dig->val, 0);
        b_dig = b_dig->next;
        if (b_dig == NULL) return;
        dest_dig = get_next_digit(dest_dig);
    }
}

Number *product(Number *a, Number *b) {
    Number *out = new_number(0);
    multiply_into(out, a, b);
    return out;
}

// TODO: fix
void test_multiplication(void) {
    {
        Number *a = new_number(-10);
        Number *out = new_number(0);
        out->neg = a->neg;
        scale_digits_into(out->first_digit, a->first_digit, 5, 0);
        assert(strcmp(fmtnum(*out), "-50") == 0);
        free_number(a);
        // free_number(b);
        free_number(out);
    }

    {
        Number *a = new_number(72);
        Number *b = new_number(91);
        Number *out = new_number(0);
        multiply_into(out, a, b);
        assert(strcmp(fmtnum(*out), "6552") == 0);
        free_number(a);
        free_number(b);
        free_number(out);
    }

    {
        Number *a = new_number(-4);
        Number *b = new_number(-5);
        Number *out = product(a, b);
        assert(strcmp(fmtnum(*out), "20") == 0);
        free_number(a);
        free_number(b);
        free_number(out);
    }

    {
        Number *a = new_number(-4);
        Number *b = new_number(5);
        Number *out = product(a, b);
        assert(strcmp(fmtnum(*out), "-20") == 0);
        free_number(a);
        free_number(b);
        free_number(out);
    }

}

///// comparison /////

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

///// printing /////

char *fmtnum(Number n) {
    int len = 0;
    Digit *node = n.first_digit;
    while (node != NULL) {
        len += 1;
        node = node->next;
    }
    if (n.neg) len += 1;

    char *s = malloc(len + 1);
    if (!s) {
        printf("Failed to format number\n");
        exit(EXIT_FAILURE);
    }
    s[len] = '\0';

    int i = len - 1;
    node = n.first_digit;
    while (node != NULL) {
        assert(i >= 0 && i < len);
        assert(node->val >= 0 && node->val <= 9);
        s[i] = '0' + node->val;
        node = node->next;
        i -= 1;
    }

    if (n.neg) s[0] = '-';

    return s;
}

void debugn(Number n) {
    printf(n.neg ? "(neg) " : "(pos) ");

    Digit *node = n.first_digit;
    printf("[ ");
    while (node != NULL) {
        printf("%d ", node->val);
        node = node->next;
    }
    printf("]\n");
}

// print number with newline
void printnln(Number n) {
    char *s = fmtnum(n);
    printf("%s\n", s);
    free(s);
}

// print number without newline
void printn(Number n) {
    char *s = fmtnum(n);
    printf("%s", s);
    free(s);
}


