#include <string.h>
#include <stdio.h>
#include <assert.h>

int get_index(char c) {
    if      (c == 'r') return 0;
    else if (c == 'o') return 1;
    else if (c == 'y') return 2;
    else if (c == 'g') return 3;
    else if (c == 'b') return 4;
    else if (c == 'v') return 5;
    else {
        printf("invalid char: %c\n", c);
        return -1;
    }
}

int get_distance(char *inp, int len, int verbose) {
    int curr = 0;
    for (int i = 0; i < len; i++) {
        if (verbose) printf("%c\n", inp[i]);

        int col = get_index(inp[i]);
        if (col == -1) return -1;

        if (verbose) printf("moving from %d to %d\n", curr, col);
        int move = col - (curr % 6 + 1);
        if (verbose) printf("move (intermediate): %d\n", move);
        if (move < 0) move += 6;
        move += 1;
        if (verbose) printf("move: %d\n", move);
        curr += move;
    }
    return curr;
}

int part2(char *inp, int len, int verbose) {
    int counts[6] = {0};
    for (int i = 0; i < len; i++) {
        int col = get_index(inp[i]);
        if (col == -1) return -1;
        counts[col]++;
    }
    if (verbose) {
        for (int i = 0; i < 6; i++) {
            printf("[%d] : %d\n", i, counts[i]);
        }
    }

    int curr = 0;
    int start_col = 0; // 'r'

    int col = start_col;
    int next_col = col;

    while (1) {

        int diff = col - next_col;
        if (diff < 0) diff += 6;

        curr += counts[next_col] * 6 - diff;

        if (verbose) {
            printf("col: %d, next_col: %d, diff: %d\n", col, next_col, diff);
            printf("counts[next_col] * 6 - diff: %d\n", counts[next_col] * 6 - diff);
            printf("curr: %d\n", curr);
        }

        col = next_col;

        next_col = col - 1;
        if (next_col < 0) next_col += 6;
        while (counts[next_col] == 0) {
            next_col -= 1;
            if (next_col < 0) next_col += 6;

            if (next_col == start_col) return curr;
        }

        if (next_col == start_col) return curr;
    }

}

int main() {
    char *sample1 = "roygbv";
    char *sample2 = "vbgyor";
    char *sample3 = "vvvvvv";

    assert(get_distance(sample1, strlen(sample1), 0) == 11);
    assert(get_distance(sample2, strlen(sample2), 0) == 30);
    assert(get_distance(sample3, strlen(sample3), 0) == 35);

    char *input = "gogggvgoygogooooygggvyvrovogrovgyooyyrgggovogvogroryvorrgorrovvogvgogvroygoygvvovvgvroygoyrgvovvgoovyyrrroyvovvogrgvoorgggoovoyvvoogggrvroogyryygyyrogroorgogrgvyrvooyvvoggvgoygroogrovrgygggoygovgvvyrvvvovovorgggooorgvvgrrgyvgyoyogvgoyyovgoyrvvogvyvovoovoogrvggoggoooyoorgorrgrrvyrvyyggorggoogyrgyoovrgrgogorgyoovvrrovooorrovvorrryrvvorryrvgggvogrorrvoroggovvggoovovgoygvgrvgooorvvooooyyoogvroyrgorggrggogyygogggggyrogygrvgrooovoooorvoyrovvgygororvvvvrovroygyogryoogyyogogvygyororrgvgrggorgggvvvogrygrroyvoorovrovvgorgvygrvvovoyvovggyovoygggovrooygggovggogvrgvgrooogooooyoovrrgggggoogvyorvorvgggggyroryogrrgryoyvrgvgorgogoogovyvvyggvgrgroyrvgggogovvvovgrvvgooogggyvrggyrovvggrvvgggrrrvgvgoorvgogvryrvorvrvgoyoogoovgvgyygggyvgvyggoogrvoogovoyryvvvvgvrogovyovorrorgggyvvvvvgyvgvrgyvggvyggrogogrogoyrogoogoyoyovygoggvrgogovoggyyrgogggrggvoorvyooogyorooggrvyyogryggogrovvgvyvgyooovggrgyrrgovvgyroovyovggvyygggrgvrrggvvyggvvoovvvrovyvvgvovogrgvgvogoyrvovvogovgyvroorvgyovoyvgoooorgogrooyg";
    printf("part1: %d\n", get_distance(input, strlen(input), 0));

    char *sample4 = "rybryb";
    char *sample5 = "vrvbvg";
    char *sample6 = "groovyyoyo";
    char *sample7 = "roygbvroygbvroygbv";

    assert(part2(sample4, strlen(sample4), 0) == 32);
    assert(part2(sample5, strlen(sample5), 0) == 33);
    assert(part2(sample6, strlen(sample6), 0) == 55);
    assert(part2(sample7, strlen(sample7), 0) == 103);

    printf("part2: %d\n", part2(input, strlen(input), 0));
}

// echo day2.c | entr -s 'gcc day2.c -o out/day2 && ./out/day2'
