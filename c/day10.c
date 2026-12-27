#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include "lib/number-v2.c"
#include "lib/read-v1.c"

bool get_grid_dimensions(char **inp, int *w, int *h) {
    char *line;
    *h = 0;
    while ((line = strsep(inp, "\n")) != NULL && strlen(line) > 0) {
        *w = strlen(line);
        (*h)++;
    }
    return *h > 0;
}

const char **parse_grid(char **str, int w, int h) {
    char **grid = malloc(h * sizeof(char*));
    char *line;

    for (int row = 0; row < h; row++) {
        grid[row] = (char*)malloc(w + 1);
        memcpy(grid[row], strtok_r(*str, "\n", str), w);
    }

    return (const char **)grid;
}

void free_grid(char **grid, int h) {
    for (int i = 0; i < h; i++)
        free(grid[i]);
    free(grid);
}

void free_grid_int(int **grid, int h) {
    for (int i = 0; i < h; i++)
        free(grid[i]);
    free(grid);
}

int print_grid(const char **grid, int w, int h) {
    int screen_height = 80;
    if (h > screen_height) h = screen_height;
    for (int row = 0; row < h; row++) {
        for (int col = 0; col < w; col++) {
            printf("\e[90m" "%c" "\e[0m", grid[row][col]); // grey
        }
        printf("\n");
    }
    return 0;
}

int print_value_grid(const char **grid, int w, int h) {
    int screen_height = 80;
    if (h > screen_height) h = screen_height;
    for (int row = 0; row < h; row++) {
        for (int col = 0; col < w; col++) {
            printf("%3d", grid[row][col]);
        }
        printf("\n");
    }
    return 0;
}

int **create_value_grid(int w, int h) {
    int **grid = malloc(h * w * sizeof(int));

    for (int i = 0; i < h; i++) {
        grid[i] = malloc(w * sizeof(int));
        for (int j = 0; j < w; j++)
            grid[i][j] = -1;
    }

    return grid;
}

bool check_for_movement(const char **grid, int **value_grid, int w, int h) {
    bool modified = false;
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {

            if (grid[i][j] == 'S') {

                if (value_grid[i][j] != 0) {
                    value_grid[i][j] = 0;
                    modified = true;
                }

            } else if (grid[i][j] == '.' || grid[i][j] == '@') {

                int neighbor_val = -1;

                if (i > 0) {
                    int v = value_grid[i - 1][j];
                    if (v != -1 && (neighbor_val == -1 || v < neighbor_val))
                        neighbor_val = v;
                }

                if (i < h - 1) {
                    int v = value_grid[i + 1][j];
                    if (v != -1 && (neighbor_val == -1 || v < neighbor_val))
                        neighbor_val = v;
                }

                if (j > 0) {
                    int v = value_grid[i][j - 1];
                    if (v != -1 && (neighbor_val == -1 || v < neighbor_val))
                        neighbor_val = v;
                }

                if (j < w - 1) {
                    int v = value_grid[i][j + 1];
                    if (v != -1 && (neighbor_val == -1 || v < neighbor_val))
                        neighbor_val = v;
                }

                if (neighbor_val != -1 && (value_grid[i][j] == -1 || neighbor_val + 1 < value_grid[i][j])) {
                    modified = true;
                    value_grid[i][j] = neighbor_val + 1;
                }

            }

        }
    }
    return modified;
}

int get_region_value(const char **grid, const int **value_grid, int w, int h) {
    int res = 0;
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            if (grid[i][j] != '@') continue;
            assert(value_grid[i][j] != -1);
            res += value_grid[i][j];
        }
    }
    return res;
}

char *part1(char *inp, bool verbose) {
    char *sdim = strdup(inp);
    char *sparse = strdup(inp);

    char *sdim_orig = sdim;
    char *sparse_orig = sparse;

    int w, h;
    const char **grid;
    int **value_grid;

    Number *acc = new_number(1);
    while (get_grid_dimensions(&sdim, &w, &h)) {

        grid = parse_grid(&sparse, w, h);

        value_grid = create_value_grid(w, h);

        if (verbose)
            print_grid(grid, w, h);

        while(check_for_movement(grid, value_grid, w, h));

        int region_value = get_region_value(grid, (const int**)value_grid, w, h);

        free_grid_int(value_grid, h);
        free_grid((char **)grid, h);

        /* acc *= region_value; */
        Number *r = new_number(region_value);
        Number *prod = product(acc, r);

        free_number(acc);
        free_number(r);

        acc = prod;

        if (verbose) {
            printf("acc: ");
            printnln(*acc);
        }
    }

    char *res = fmtnum(*acc);

    free_number(acc);

    free(sparse_orig);
    free(sdim_orig);

    return res;
}

int main() {
    test_addition();
    test_subtraction();
    test_multiplication();

    char *sample2 =
        "###################\n"
        "#@#...#@....#@....#\n"
        "#.#.#.#.###.#.#####\n"
        "#...#.#.#.#.#.#...#\n"
        "#.#####.#.#.#.#.#.#\n"
        "#....S#...#S#...#S#\n"
        "###################\n"
        "\n"
        "#########################\n"
        "#@..#.#@....#@..#.#@....#\n"
        "#.###.#.#####.#.#.#####.#\n"
        "#.....#.#...#.#.#.#.#...#\n"
        "#####.#.#.###.###.#.#.###\n"
        "#....S#....S#....S#....S#\n"
        "#########################\n"
        "\n"
        "#########################\n"
        "#@..#...#@....#.#@......#\n"
        "#.#.#.#.#.#####.#.#.#####\n"
        "#.#...#.#.#.....#.#.....#\n"
        "#.#######.#.###.#.#####.#\n"
        "#...#...#.#...#.#.#...#.#\n"
        "#.#.#.###.###.#.#.###.#.#\n"
        "#.#....S#.....#S#...#..S#\n"
        "#########################\n";
    {
        char *res = part1(sample2, false);
        assert(strcmp(res, "48384") == 0);
        free(res);
    }
    {

        char *contents = read_file("../inputs/day10.txt");
        char *res = part1(contents, false);
        printf("Part 1: %s\n", res);
        free(res);
        free(contents);
    }

    return 0;
}
