#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int get_top_three(int counts[], int counts_len, int res[]) {
    for (int i = 0; i < counts_len; i++) {
        int j = i;

        if (res[0] < 0 || counts[j] > counts[res[0]]) {
            int temp = res[0];
            res[0] = j;
            j = temp;
        }

        if (j < 0) { continue; }

        if (res[1] < 0 || counts[j] > counts[res[1]]) {
            int temp = res[1];
            res[1] = j;
            j = temp;
        }

        if (j < 0) { continue; }

        if (res[2] < 0 || counts[j] > counts[res[2]]) {
            res[2] = j;
        }

    }
    printf("%d, %d, %d\n", res[0], res[1], res[2]);
    printf("%d\n", res[0] * res[1] * res[2]);
    return 0;
}

int get_bottom_three(int counts[], int counts_len, int res[]) {
    for (int i = 0; i < counts_len; i++) {
        if (counts[i] == 0) continue;

        int j = i;

        if (res[0] < 0 || counts[j] < counts[res[0]]) {
            int temp = res[0];
            res[0] = j;
            j = temp;
        }

        if (j < 0) { continue; }

        if (res[1] < 0 || counts[j] < counts[res[1]]) {
            int temp = res[1];
            res[1] = j;
            j = temp;
        }

        if (j < 0) { continue; }

        if (res[2] < 0 || counts[j] < counts[res[2]]) {
            res[2] = j;
        }

    }
    printf("%d, %d, %d\n", res[0], res[1], res[2]);
    printf("%d\n", res[0] * res[1] * res[2]);
    return 0;
}

int main() {
    char *sample =
        "57\n"
        "57\n"
        "55\n"
        "57\n"
        "76\n"
        "78\n"
        "57\n"
        "45\n"
        "43\n"
        "78\n"
        "43\n"
        "76\n"
        "43\n"
        "78\n"
        "57\n"
        "45\n"
        "57\n"
        "76\n"
        "43\n"
        "43\n"
        "76";

    char *p = sample;
    char *end;

    int counts_sample[1000] = {0};

    while (1) {
        long l = strtol(p, &end, 10);
        if (p == end) break;
        if (l >= 1000) return 1;
        counts_sample[l] += 1;
        p = end;
    }

    int top3_sample[3] = {-1, -1, -1};
    printf("top 3:\n");
    get_top_three(counts_sample, 1000, top3_sample);

    int bot3_sample[3] = {-1, -1, -1};
    printf("bottom 3:\n");
    get_bottom_three(counts_sample, 1000, bot3_sample);

    int counts[1000] = {0};

    FILE* file = fopen("input.txt", "r");
    char line[5];
    while (fgets(line, sizeof(line), file)) {
        long l = strtol(line, &end, 10);
        if (l >= 1000) return 1;
        counts[l] += 1;
    }

    int res2[3] = {-1, -1, -1};
    get_top_three(counts, 1000, res2);

    int top3[3] = {-1, -1, -1};
    printf("top 3:\n");
    get_top_three(counts, 1000, top3);

    int bot3[3] = {-1, -1, -1};
    printf("bottom 3:\n");
    get_bottom_three(counts, 1000, bot3);

    return 0;
}

// gcc main.c -o out/main && ./out/main
// echo main.c | entr -s 'gcc main.c -o out/main && ./out/main'
