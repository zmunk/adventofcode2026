#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include "lib/day9.c"

const char **parse_grid(char *inp, int *w, int *h) {
    char *line = strtok(strdup(inp), "\n");
    *h = 0;
    *w = strlen(line);
    while (line != NULL) {
        (*h)++;
        line = strtok(NULL, "\n");
    }
    char **grid = (char**)malloc(*h * sizeof(char*));

    line = strtok(strdup(inp), "\n");

    int row = 0;
    while (line != NULL) {
        grid[row] = (char*)malloc(*w * sizeof(char) + 1);
        memcpy(grid[row], line, *w);
        line = strtok(NULL, "\n");
        row++;
    }

    return (const char **)grid;
}

bool get_grid_dimensions(char **inp, int *w, int *h, bool verbose) {
    char *line;
    *h = 0;
    if (verbose) {
        printf("verbose\n");
    }
    while ((line = strsep(inp, "\n")) != NULL && strlen(line) > 0) {
        if (verbose) printf("line: %s\n", line);
        *w = strlen(line);
        (*h)++;
    }
    return *h > 0;
}

const char **parse_grid_v2(char **str, int w, int h) {
    char **grid = malloc(h * sizeof(char*));
    char *line;
    // char *line = strtok(*inp, "\n");

    // line = 
    for (int row = 0; row < h; row++) {
        grid[row] = (char*)malloc(w + 1);
        memcpy(grid[row], strtok_r(*str, "\n", str), w);
        // line = strtok(NULL, "\n");
    }
    // line = strtok(NULL, "\n");
    // *inp = line;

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

            bool debugging = false;

            // if (i == 5 && j == 4) {
            //     debugging = true;
            // }

            if (debugging) {
                printf("i, j: %d, %d\n", i, j);
                printf("grid[i][j]: %c\n", grid[i][j]);
                printf("value_grid[i][j]: %d\n", value_grid[i][j]);
            }

            if (grid[i][j] == 'S') {

                if (value_grid[i][j] != 0) {
                    value_grid[i][j] = 0;
                    modified = true;
                }

                bool verbose = false;
                if (verbose) {
                    printf("S at (%d, %d)\n", i, j);
                    printf("val(S): %d\n", value_grid[i][j]);
                    if (i > 0 && grid[i - 1][j] == '.')
                        printf("Empty above\n");
                    if (i < h - 1 && grid[i + 1][j] == '.')
                        printf("Empty below\n");
                    if (j > 0 && grid[i][j - 1] == '.')
                        printf("Empty empty to the left\n");
                    if (j < w - 1 && grid[i][j + 1] == '.')
                        printf("Empty empty to the right\n");
                    printf("\n");
                }

            } else if (grid[i][j] == '.' || grid[i][j] == '@') {

                int neighbor_val = -1;

                if (i > 0) {
                    int v = value_grid[i - 1][j];
                    if (debugging) printf("value_grid[i - 1][j]: %d\n", v);
                    if (v != -1 && (neighbor_val == -1 || v < neighbor_val))
                        neighbor_val = v;
                }

                if (i < h - 1) {
                    int v = value_grid[i + 1][j];
                    if (debugging) printf("value_grid[i + 1][j]: %d\n", v);
                    if (v != -1 && (neighbor_val == -1 || v < neighbor_val))
                        neighbor_val = v;
                }

                if (j > 0) {
                    int v = value_grid[i][j - 1];
                    if (debugging) printf("value_grid[i][j - 1]: %d\n", v);
                    if (v != -1 && (neighbor_val == -1 || v < neighbor_val))
                        neighbor_val = v;
                }

                if (j < w - 1) {
                    int v = value_grid[i][j + 1];
                    if (debugging) printf("value_grid[i][j + 1]: %d\n", v);
                    if (v != -1 && (neighbor_val == -1 || v < neighbor_val))
                        neighbor_val = v;
                }
                if (debugging) printf("neighbor_val: %d\n", neighbor_val);

                if (neighbor_val != -1 && (value_grid[i][j] == -1 || neighbor_val + 1 < value_grid[i][j])) {
                    modified = true;
                    value_grid[i][j] = neighbor_val + 1;
                    if (debugging) printf("value_grid[i][j]: %d\n", value_grid[i][j]);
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
            // printf("(%d, %d)\n", i, j);
            if (grid[i][j] != '@') continue;
            // printf("grid[%d][%d]: %c\n", i, j, grid[i][j]);
            // printf("value_grid[%d][%d]: %c\n", i, j, value_grid[i][j]);
            assert(value_grid[i][j] != -1);
            res += value_grid[i][j];
        }
    }
    return res;
}


int foo() {
    char *sample =
        "###################\n"
        "#@#...#@....#@....#\n"
        "#.#.#.#.###.#.#####\n"
        "#...#.#.#.#.#.#...#\n"
        "#.#####.#.#.#.#.#.#\n"
        "#....S#...#S#...#S#\n"
        "###################\n";

    int w, h;

    const char **grid = parse_grid(sample, &w, &h);

    int **value_grid = create_value_grid(w, h);

    while(check_for_movement(grid, value_grid, w, h));
    printf("%d\n", get_region_value(grid, (const int**)value_grid, w, h));

    free_grid_int(value_grid, h);
    free_grid((char **)grid, h);


}

char *read_file(char filename[]) {
    char *contents = (char*)malloc(1);
    FILE* file = fopen(filename, "r");
    char buffer[150];
    contents[0] = '\0';
    while (fgets(buffer, sizeof(buffer), file)) {
        contents = (char*)realloc(contents, strlen(contents) + strlen(buffer) + 1);
        strcat(contents, buffer);
    }
    fclose(file);
    return contents;
}

Number copy_number(Number n) {
    Digit *orig_curr = n.first_digit;

    Digit *new_curr = new_digit(orig_curr->val);
    Digit *first_digit = new_curr;

    while ((orig_curr = orig_curr->next)) {
        new_curr = new_curr->next = new_digit(orig_curr->val);
    }

    return (Number){ .first_digit = first_digit, .neg = n.neg };

}

void part1(char *inp, bool verbose, Number *acc_temp) {
    char *sdim = strdup(inp);
    char *sparse = strdup(inp);

    char *sdim_orig = sdim;
    char *sparse_orig = sparse;

    int w, h;
    const char **grid;
    int **value_grid;

    Number acc_orig = new_number(1);
    Number *acc = &acc_orig;
    // multiply_into(acc, &p, &s);
    // int acc = 1;
    while (get_grid_dimensions(&sdim, &w, &h, false)) {
    // for (int i = 0; i < 3; i++) {
        // printf("i: %d\n", i);


        // printf("dim: (%d, %d)\n", w, h);
        grid = parse_grid_v2(&sparse, w, h);
        // print_grid(grid, w, h);

        value_grid = create_value_grid(w, h);
        // print_value_grid((const char **)value_grid, w, h);
        // printf("value_grid: %d\n", **value_grid);
        // print_grid(value_grid);
        // printf("value_grid: %d\n", value_grid);

        while(check_for_movement(grid, value_grid, w, h));
        printf("DEBUG 1\n");


        int region_value = get_region_value(grid, (const int**)value_grid, w, h);

        free_grid_int(value_grid, h);

        printf("DEBUG 2\n");

        free_grid((char **)grid, h);

        // printf("region_value: %d\n", region_value);
        // acc *= region_value;
        Number r = new_number(region_value);
        // Number t = new_number(2);
        // printf("DEBUG 5\n");
        // Number acc_new = new_number(0);
        // multiply_into(&acc, &t, &r);
        // scale_digits_into(acc.first_digit, acc.first_digit, region_value, 0);
        // printf("DEBUG 6\n");
        //
        // Number prod = product(acc, &r);
        // free(acc);
        // acc = &prod;
        // multiply_into(acc, acc, &r);
        free_number(r);
        free_number(t);

        // if (verbose) printf("region_value: %d\n", region_value);
        // if (verbose) printf("acc: %d\n", acc);

        printf("DEBUG 3\n");
        // printf("----\n");
    }
    print_number(acc);
    free_number(acc);

    // get_grid_dimensions(&sdim, &w, &h, true);

    free(sparse_orig);
    free(sdim_orig);

    // return &acc;
    // printf("acc: %d\n", acc);

}

int main() {
    Number n = new_number(529892);
    Number m = copy_number(n);
    print_number(n);
    print_number(m);
    free_number(n);
    free_number(m);
    return 0;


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
    Number res = new_number(1);
    part1(sample2, false, &res);

    // Number res = part1(sample2, false);
    // print_number(res);
    free_number(res);
    // assert(part1(sample2, false) == 48384);
    // printf("%d\n", part1(sample2));
    // char *contents = read_file("../inputs/day10.txt");
    // printf("%d\n", part1(contents, true));
    // free(contents);
    return 0;
    //
    //
    // char *sdim = strdup(sample2);
    // char *sparse = strdup(sample2);
    //
    // char *sdim_orig = sdim;
    // char *sparse_orig = sparse;
    //
    // int w, h;
    // const char **grid;
    // int **value_grid;
    //
    // for (int i = 0; i < 3; i++) {
    //     get_grid_dimensions(&sdim, &w, &h, false);
    //     printf("dim: (%d, %d)\n", w, h);
    //     grid = parse_grid_v2(&sparse, w, h);
    //     print_grid(grid, w, h);
    //
    //     value_grid = create_value_grid(w, h);
    //
    //     while(check_for_movement(grid, value_grid, w, h));
    //
    //     printf("%d\n", get_region_value(grid, (const int**)value_grid, w, h));
    //
    //     free_grid_int(value_grid, h);
    //     free_grid((char **)grid, h);
    //
    //     printf("----\n");
    // }
    //
    // free(sparse_orig);
    // free(sdim_orig);
    //
    // char *contents = read_file("../inputs/day10.txt");
    //
    // sdim = strdup(contents);
    // sparse = strdup(contents);
    //
    // sdim_orig = sdim;
    // sparse_orig = sparse;
    //
    // int acc = 1;
    // for (int i = 0; i < 5; i++) {
    //     get_grid_dimensions(&sdim, &w, &h, false);
    //     printf("dim: (%d, %d)\n", w, h);
    //     grid = parse_grid_v2(&sparse, w, h);
    //
    //     value_grid = create_value_grid(w, h);
    //
    //     while(check_for_movement(grid, value_grid, w, h));
    //
    //     int region_value = get_region_value(grid, (const int**)value_grid, w, h);
    //     printf("%d\n", region_value);
    //
    //     acc *= region_value;
    //     printf("acc: %d\n", acc);
    //
    //     free_grid_int(value_grid, h);
    //     free_grid((char **)grid, h);
    //
    //     printf("----\n");
    // }
    //
    // free(sparse_orig);
    // free(sdim_orig);
    // free(contents);



}
