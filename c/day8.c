#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <assert.h>
#include <math.h>

char *get_password(char *init_seed, int pw_start, int pw_len) {
    int required_length = pw_start + pw_len - 1;

    char *seed = malloc((required_length + 1) * sizeof(char));
    strcpy(seed, init_seed);

    int size = strlen(seed);

    int j = 1;
    while (size < required_length) {
        for (int i = 2 * j - 2; i > j - 2; i--) {
            seed[size++] = seed[i];
            if (size == required_length) break;
        }
        seed[size] = '\0';
        j++;
    }

    char *pw = malloc((pw_len + 1) * sizeof(char));
    strcpy(pw, &seed[pw_start - 1]);
    free(seed);

    return pw;
}

long get_char_offset(long i, int seedlen) {
    long b = floor(sqrt(2 * i + 0.25 - 2 * seedlen) - 0.5);
    long block_offset = i - (b * (b + 1) / 2 + seedlen);
    long block_init_val = floor(- b * b / 2 + 3 * b / 2) - seedlen;
    return block_init_val - 2 * block_offset;
}

char *get_password_v2(char *init_seed, long int pw_start, int pw_len) {
    int seedlen = strlen(init_seed);
    char *pw = malloc(pw_len + 1);
    pw[pw_len] = '\0';
    for (int i = 0; i < pw_len; i++) {
        long j = pw_start - 1 + i;
        while (j >= seedlen)
            j += get_char_offset(j, seedlen);
        pw[i] = init_seed[j];
    }
    return pw;
}

int main() {
    char *pw;

    pw = get_password("abcde", 60, 8);
    assert(strcmp(pw, "dceacbed") == 0);
    free(pw);

    pw = get_password("mqgvswdt", 1243, 16);
    printf("Part 1: %s\n", pw);
    free(pw);

    char *seed = "mqgvswdt";
    pw = get_password_v2("abcde", 100000000000060, 8);
    assert(strcmp(pw, "edebcaac") == 0);
    free(pw);

    get_password_v2("mqgvswdt", 100000000001243, 16);
    printf("Part 2: %s\n", pw);
    free(pw);
}
