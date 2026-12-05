#include <stdbool.h>
#include <string.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

int to_oct(int n) {
    char octal_digits[6];
    sprintf(octal_digits, "%o", n);
    return atoi(octal_digits);
}

int replace_digit(int n, char from, char to) {
    char digits[5];
    sprintf(digits, "%d", n);
    for (int j = 0; j < strlen(digits); j++) {
        if (digits[j] == from)
            digits[j] = to;
    }
    return atoi(digits);
}

int set_flag(bool (*flags)[10000], int index, char *reason, bool verbose) {
    if (index >= 10000) return 1;
    if (verbose) printf("setting %d (reason: %s)\n", index, reason);

    (*flags)[index] = true;

    return 0;
}

// [*9] [7] [0->2] [*6] [9] [oct] [bksp] [1->9] [/3]
int step(bool (*flags)[10000], bool verbose) {
    bool next_flags[10000] = {0};
    bool modified = false;

    for (int i = 0; i < 10000; i++) {
        if (!(*flags)[i]) continue;
        if (verbose)
            printf("i: %d\n", i);

        /* multiplying by 9 */
        set_flag(&next_flags, i * 9, "[*9]", verbose);

        /* appending 7 */
        set_flag(&next_flags, i * 10 + 7, "[7]", verbose);

        /* replacing 0 with 2 */
        set_flag(&next_flags, replace_digit(i, '0', '2'), "[0->2]", verbose);

        /* multiplying by 6 */
        set_flag(&next_flags, i * 6, "[*6]", verbose);

        /* appending 9 */
        set_flag(&next_flags, i * 10 + 9, "[9]", verbose);

        /* converting to octal */
        set_flag(&next_flags, to_oct(i), "[oct]", verbose);

        /* backspace */
        set_flag(&next_flags, i / 10, "[bksp]", verbose);

        /* replacing 1 with 9 */
        set_flag(&next_flags, replace_digit(i, '1', '9'), "[1->9]", verbose);

        /* dividing by 3 */
        set_flag(&next_flags, i / 3, "[/3]", verbose);
    }
    // if (!modified) return 1;

    for (int i = 0; i < 10000; i++) {
        if (next_flags[i] && !(*flags)[i]) {
            modified = true;
            (*flags)[i] = true;
        }
    }

    return !modified;
}


// [9] [*9] [/2] [1->9] [oct] [bksp]
int sample_step(bool (*flags)[10000], bool verbose) {
    bool next_flags[10000] = {0};

    for (int i = 0; i < 10000; i++) {
        if (!(*flags)[i]) continue;

        if (verbose) printf("i: %d\n", i);

        set_flag(&next_flags, i * 10 + 9, "[9]", verbose);

        set_flag(&next_flags, i * 9, "[*9]", verbose);

        set_flag(&next_flags, i / 2, "[/2]", verbose);

        set_flag(&next_flags, replace_digit(i, '1', '9'), "[1->9]", verbose);

        set_flag(&next_flags, to_oct(i), "[oct]", verbose);

        set_flag(&next_flags, i / 10, "[bksp]", verbose);
    }

    bool modified = false;

    for (int i = 0; i < 10000; i++) {
        if (next_flags[i] && !(*flags)[i]) {
            modified = true;
            (*flags)[i] = true;
        }
    }
    return !modified;

}

int get_sum(bool flags[10000]) {
    int acc = 0;
    for (int i = 0; i < 10000; i++) {
        if (flags[i]) acc += i;
    }
    return acc;
}

int sample_test() {
    bool flags[10000] = {0};

    // first step
    flags[9] = true;

    // second step
    sample_step(&flags, false);

    // third step
    sample_step(&flags, false);

    return get_sum(flags);
}

int main() {

    assert(replace_digit(28, '8', '9') == 29);
    assert(replace_digit(101, '1', '8') == 808);
    assert(sample_test() == 4268);

    bool flags[10000] = {0};

    // first step
    flags[2] = true;
    flags[7] = true;
    flags[9] = true;

    // second step
    step(&flags, false);

    // third step
    step(&flags, false);

    printf("part1: %d\n", get_sum(flags));

    // part 2 (sample)
    bool flags2[10000] = {0};

    // first step
    flags2[9] = true;

    // part 2 (sample)
    while (sample_step(&flags2, false) == 0) {}
    assert(get_sum(flags2) == 35332647);

    // part 2

    bool flags_part2[10000] = {0};

    // first step
    flags_part2[2] = true;
    flags_part2[7] = true;
    flags_part2[9] = true;

    while(step(&flags_part2, false) == 0) {}
    printf("part2: %d\n", get_sum(flags_part2));

    return 0;
}

