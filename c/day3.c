#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include "lib/hash.c"
#include <stdint.h>

#define HS_NUM_ENTRIES 100

int part1(char inp[], bool verbose) {
    /* allocate flags */
    int flags_size = 2;
    bool **flags = (bool**)malloc(flags_size * sizeof(bool*));

    char *line = strtok(inp, "\n");

    int w = strlen(line); // width

    int num_squares = 0;

    int row = 0;
    while (line != NULL) {

        /* reallocation */
        if (row == flags_size) {
            flags_size *= 2;
            flags = (bool**)realloc(flags, flags_size * sizeof(bool*));
        }

        flags[row] = calloc(strlen(line), sizeof(bool));

        for (int col = 0; col < strlen(line); col++) {
            if (line[col] == '#') {
                flags[row][col] = true;

                for (int ocol = 0; ocol < col; ocol++) {
                    if (!flags[row][ocol]) continue;
                    int orow = row - col + ocol;
                    if (orow < 0) continue;
                    if (!flags[orow][col]) continue;
                    if (!flags[orow][ocol]) continue;

                    if (verbose) printf("Found square: rows %d and %d, cols %d and %d\n", orow, row, ocol, col);
                    num_squares++;
                }
            }
        }

        line = strtok(NULL, "\n");
        row++;
    }

    int h = row;

    for (int row = 0; row < h; row++) {
        for (int col = 0; col < w; col++) {
            if (verbose) printf("%d", flags[row][col]);
        }
        if (verbose) printf("\n");
    }

    /* free flags */
    for (int i = 0; i < flags_size; i++) free(flags[i]);
    return num_squares;
}

int part2(char inp[], bool verbose) {
    /* allocate flags */
    int flags_size = 2;
    bool **flags = (bool**)malloc(flags_size * sizeof(bool*));

    char *line = strtok(inp, "\n");

    int w = strlen(line); // width

    int num_squares = 0;

    int row = 0;
    while (line != NULL) {

        /* reallocation */
        if (row == flags_size) {
            flags_size *= 2;
            flags = (bool**)realloc(flags, flags_size * sizeof(bool*));
        }

        flags[row] = calloc(strlen(line), sizeof(bool));

        for (int col = 0; col < strlen(line); col++) {
            if (line[col] != '#') continue;

            flags[row][col] = true;
            printf("flags[%d][%d]: %d\n", row, col, flags[row][col]);

            int l1 = 0;
            while (true) {
                int right_col = col + l1;
                if (l1 + 2 > row || right_col >= w) break;

                int l2 = 0;
                while (true) {
                    int left_col = col - 1 - l2;
                    int top_row = row - l1 - l2 - 1;
                    if (left_col < 0 || top_row < 0) break;

                    // if (!flags[row][col]) continue;                   // bottom corner
                    if (flags[row - 1 - l2][right_col]    // right corner
                     && flags[top_row][col - 1 + l1 - l2] // top corner
                     && flags[row - l1][left_col]         // left corner
                                                          ) {

                        printf("found square\n");
                    }


                    l2++;
                }


                l1++;
            }

            // for (int ocol = 0; ocol < col; ocol++) {
            //     if (!flags[row][ocol]) continue;
            //     int orow = row - col + ocol;
            //     if (orow < 0) continue;
            //     if (!flags[orow][col]) continue;
            //     if (!flags[orow][ocol]) continue;
            //
            //     if (verbose) printf("Found square: rows %d and %d, cols %d and %d\n", orow, row, ocol, col);
            //     num_squares++;
            // }

        }

        line = strtok(NULL, "\n");
        row++;
    }

    int h = row;

    // for (int row = 0; row < h; row++) {
    //     for (int col = 0; col < w; col++) {
    //         if (verbose) printf("%d", flags[row][col]);
    //     }
    //     if (verbose) printf("\n");
    // }

    /* free flags */
    for (int i = 0; i < flags_size; i++) free(flags[i]);
    return num_squares;
}

char *read_file(char filename[], char *contents) {
    FILE* file = fopen(filename, "r");
    char buffer[150];
    contents[0] = '\0';
    while (fgets(buffer, sizeof(buffer), file)) {
        contents = (char*)realloc(contents, strlen(contents) + strlen(buffer) + 1);
        strcat(contents, buffer);
    }
    pclose(file);
    return contents;
}

// struct coords {
//     int row;
//     int col;
// };

#define HASHSET_ENTRY_COUNT 4

int add_coords_to_set(int row, int col, uint64_t *hashtable[], int ht_entries_sizes[]) {
    uint64_t hash = hash_coords(row, col);
    int lookup_index = (hash % HASHSET_ENTRY_COUNT + HASHSET_ENTRY_COUNT) % HASHSET_ENTRY_COUNT;

    if (hashtable[lookup_index] == NULL) {
        assert(ht_entries_sizes[lookup_index] == 0);
        ht_entries_sizes[lookup_index] = 1;
        hashtable[lookup_index] = (uint64_t*)malloc(ht_entries_sizes[lookup_index] * sizeof(bool));
        hashtable[lookup_index][0] = hash;
    } else {
        printf("row: %d\n", row);
        printf("col: %d\n", col);
        printf("lookup_index: %d\n", lookup_index);
        printf("Not implemented\n");
        return 1;
    }
}

bool check_coords_in_set(int row, int col, uint64_t *hashtable[], int ht_entries_sizes[]) {
    uint64_t hash = hash_coords(row, col);
    int lookup_index = (hash % HASHSET_ENTRY_COUNT + HASHSET_ENTRY_COUNT) % HASHSET_ENTRY_COUNT;

    if (hashtable[lookup_index] == NULL) return false;

    for (int i = 0; i < ht_entries_sizes[lookup_index]; i++) {
        if (hash == hashtable[lookup_index][i])
            return true;
    }

    return false;
}


struct square {
    uint64_t *hashset_entries[HASHSET_ENTRY_COUNT]; // stores hashes of corner coordinates
    int hashset_entries_sizes[HASHSET_ENTRY_COUNT];
};

int add_coords_to_set_v2(int row, int col, struct square* square) {
    add_coords_to_set(
        row,
        col,
        square->hashset_entries,
        square->hashset_entries_sizes
    );
}

int check_coords_in_set_v2(int row, int col, struct square* square) {
    check_coords_in_set(
        row,
        col,
        square->hashset_entries,
        square->hashset_entries_sizes
    );
}

struct coords {
    int row;
    int col;
};

int find_squares(char **grid, int w, int h, struct square** squares, int *num_squares, struct coords (**squares_arr)[4]) {
    for (int row = 0; row < h; row++) {
        for (int col = 0; col < w; col++) {
            if (grid[row][col] != '#') continue;

            for (int ocol = 0; ocol < col; ocol++) {
                if (grid[row][ocol] != '#') continue;
                int orow = row - col + ocol;
                if (orow < 0) continue;
                if (grid[orow][col] != '#') continue;
                if (grid[orow][ocol] != '#') continue;

                // found a square
                printf("found a square\n");

                (*num_squares)++;

                *squares_arr = realloc(*squares_arr, (*num_squares) * 4 * sizeof(struct coords*));
                // (*squares_arr)[0][0] = (struct coords){};//[0] = (struct coords) {0};
                // for (int i = 0; i < 4; i++) squares_arr[(*num_squares) - 1][i] = (struct coords){0};
                // for (int i = 0; i < 4; i++) printf("%d,", squares_arr[0][i].row);
                // for (int i = 0; i < 4; i++) squares_arr[*num_squares - 1][i] = (struct coords){row, col};

                squares = (struct square**)realloc(squares, (*num_squares) * sizeof(struct square *));
                squares[*num_squares - 1] = calloc(1, sizeof(struct square));

                struct square* sq = squares[*num_squares - 1];

                add_coords_to_set_v2(row, col, sq);
                add_coords_to_set_v2(row, ocol, sq);
                add_coords_to_set_v2(orow, col, sq);
                add_coords_to_set_v2(orow, ocol, sq);
            }
        }
    }
}


int main() {

    char sample1[] =
        "#.###\n"
        ".##.#\n"
        "##.##\n"
        ".#.#.\n"
        ".##.#";

    char sample2[] =
        "#.#.#\n"
        ".....\n"
        "#.#.#\n"
        ".....\n"
        "#.#.#\n";

    assert(part1(sample1, false) == 1);
    assert(part1(sample2, false) == 5);

    char *contents = (char*)malloc(1);
    contents[0] = '\0';
    contents = read_file("../inputs/day2.txt", contents);

    free(contents);

    char *sample3 =
        "#.###\n"
        ".##.#\n"
        "##.##\n"
        ".#.#.\n"
        ".##.#\n";

    // printf("%s\n", sample3);
    char *line = strtok(strdup(sample3), "\n");
    int num_rows = 0;
    printf("num_rows: %d\n", num_rows);
    int num_cols = strlen(line);
    printf("num_cols: %d\n", num_cols);
    while (line != NULL) {
        num_rows++;
        line = strtok(NULL, "\n");
    }
    printf("grid: (%d, %d)\n", num_rows, num_cols);
    char **grid = (char**)malloc(num_rows * sizeof(char*));

    line = strtok(strdup(sample3), "\n");
    int row = 0;
    while (line != NULL) {
        grid[row] = (char*)malloc(num_cols * sizeof(char) + 1);
        memcpy(grid[row], line, num_cols);
        row++;
        line = strtok(NULL, "\n");
    }


    int num_squares = 0;
    struct square** squares = (struct square**)malloc(0);

    // int (*squares_arr)[4] = malloc(0);
    //
    // squares_arr = realloc(squares_arr, sizeof(int[4]));
    // for (int i = 0; i < 4; i++) squares_arr[0][i] = 0;

    struct coords (**squares_arr)[4] = malloc(0);

    // squares_arr = realloc(squares_arr, 4 * sizeof(struct coords));
    // for (int i = 0; i < 4; i++) squares_arr[0][i] = (struct coords){};

    // printf("kdkdkdk\n");

    find_squares(grid, num_cols, num_rows, squares, &num_squares, squares_arr);
    // find_squares(grid, num_cols, num_rows, squares, &num_squares, squares_arr);
    // printf("num_squares: %d\n", num_squares);

    // for (int i = 0; i < 4; i++) printf("%d,", squares_arr[0][i].row);

    // printf("\e[1;1H\e[2J"); // clear screen
    //
    // // struct square* sq = squares[0];
    // for (int sq_ind = 0; sq_ind < num_squares; sq_ind++) {
    //     for (int row = 0; row < num_rows; row++) {
    //         for (int col = 0; col < num_cols; col++) {
    //             if (check_coords_in_set_v2(row, col, squares[sq_ind])) {
    //                 printf("%c", grid[row][col]);
    //             } else {
    //                 printf("\e[90m" "%c" "\e[0m", grid[row][col]); // grey
    //             }
    //         }
    //         printf("\n");
    //     }
    //     // sleep(1);
    // }

    /* free squares */
    for (int i = 0; i < num_squares; i++) free(squares[i]);
    free(squares);

    // find_squares(grid, num_cols, num_rows, hashset, hs_entries_sizes);

    // sq.hashset_entries_sizes = {0};
    // for (int i = 0; i < 4; i++) {
    //     printf("%d\n", sq.hashset_entries_sizes[i]);
    //     printf("%d\n", sq.hashset_entries[i] == NULL);
    // }
    // printf("sq.hashset_entries: %d\n", sq.hashset_entries);
    // return 0;
    // for (int i = 0; i < 4; i++) sq.hashset_entries[i] = NULL;
    // sq.

    // };
    // int hs_entries_sizes[HS_NUM_ENTRIES] = {0};

    // uint64_t *hashset[HS_NUM_ENTRIES];
    // for (int i = 0; i < HS_NUM_ENTRIES; i++) hashset[i] = NULL;
    //
    // find_squares(grid, num_cols, num_rows, hashset, hs_entries_sizes);
    //
    // // add_coords_to_set(1, 4, hashset, hs_entries_sizes);
    //
    // /* print grid */
    // // required: grid, num_rows, num_cols
    // /* free hash table */
    // for (int i = 0; i < HS_NUM_ENTRIES; i++) {
    //     if (hashset[i] != NULL)
    //         free(hashset[i]);
    // }
    //
    // return 0;
    //
    // for (int i = 0; i < num_rows; i++) free(grid[i]);
    // free(grid);
    //
    // printf("1 %% 3: %d\n", 1 % 3);
    // printf("-1 %% 3: %d\n", -1 % 3);
    //
    //
    // // bool **hashtable = (bool**)calloc(HS_NUM_ENTRIES, sizeof(bool*));
    // // bool **hashtable = (bool**)malloc(HS_NUM_ENTRIES * sizeof(bool*));
    //
    // // printf("hashtable[0]: %d\n", &hashtable[0]);
    // // if (&(hashtable[0]) == NULL) {
    //
    //
    // /* free hash table */
    // for (int i = 0; i < HS_NUM_ENTRIES; i++) {
    //     if (hashset[i] != NULL)
    //         free(hashset[i]);
    // }
    //
}

// echo day3.c | entr -s 'gcc day3.c -o out/day3 && ./out/day3'
