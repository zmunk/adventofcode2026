#include <stdlib.h>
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

char *get_password_v2(char *init_seed, long int pw_start, int pw_len) {
    int size = strlen(init_seed);
    char *seed = malloc((size + 1) * sizeof(char));
    strcpy(seed, init_seed);

    printf("seed: %s, size: %d\n", seed, size);

    char *new_seed;
    int j, new_size;

    for (int j = 1; j < pw_start; j++) {
        if (j % 1000 == 0) printf("j: %d\n", j);
        new_size = size + j - 1;
        // printf("new_size: %d\n", new_size);
        new_seed = malloc((new_size + 1) * sizeof(char));
        new_seed[new_size] = '\0';
        // new_seed = realloc(new_seed, new_size * sizeof(char));
        for (int i = 0; i < size - 1; i++) {
            // printf("[%d] <- [%d]\n", i, i + 1);
            new_seed[i] = seed[i + 1];
        }
        for (int i = 0; i < j; i++) {
            // printf("[%d] <- [%d] (step 2)\n", new_size - i - 1, i);
            new_seed[new_size - i - 1] = seed[i];
        }
        free(seed);
        seed = new_seed;
        size = new_size;
    }
    char *pw = malloc((pw_len + 1) * sizeof(char));
    strncpy(pw, seed, pw_len);
    pw[pw_len] = '\0';   // Null-terminate the copied string
    free(seed);

    return pw;
}

int get_pw_char_index(int ind, int pw_len) {
    if (ind < pw_len) return ind;
    ind -= pw_len - 1;
    // if (ind == pw_len) return 0;

    // int i = 0;
    // // ind -= i;
    // //
    // // i = 2;
    // while (ind > i) {
    //     ind -= (i + 1);
    //     i++;
    // }
    // printf("i: %d\n", i);
    // printf("ind: %d\n", ind);

    // sqrt(1 + 8 * i);
    // sqrt(1 + 8 * ind);
    // printf("sqrt(1 + 8 * i): %f\n", );
    // int block_index = 

    // printf("%d\n", (ind + 3) * (ind + 2) / 2);


    return 0;
}

int main() {
    char *pw;

    // pw = get_password("abcde", 60, 8);
    // printf("pw: %s\n", pw);
    // free(pw);
    //
    pw = get_password("mqgvswdt", 1243, 16);
    printf("pw: %s\n", pw);
    free(pw);

    // pw = get_password_v2("abcde", 60, 8);
    // printf("pw: %s\n", pw);
    // free(pw);

    // assert(get_pw_char_index(5, 5) == 0);
    // assert(get_pw_char_index(6, 5) == 2);
    // get_pw_char_index(60 - 1, 5);
    // get_pw_char_index(60 - 1, 5);

    // pw = get_password_v2("abcde", 100000000000060, 8);
    // printf("pw: %s\n", pw);
    // free(pw);
}
