#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include <stdint.h>

int find_squares(char **grid, int w, int h) {
    int res = 0;
    for (int row = 0; row < h; row++) {
        for (int col = 0; col < w; col++) {
            if (grid[row][col] != '#') continue;

            for (int ocol = 0; ocol < col; ocol++) {
                if (grid[row][ocol] != '#') continue;
                int orow = row - col + ocol;
                if (orow < 0) continue;
                if (grid[orow][col] != '#') continue;
                if (grid[orow][ocol] != '#') continue;

                res++; // found a square
            }
        }
    }
    return res;
}

int print_grid( char **grid, int w, int h, int row, int col, int highlights [4][2], char *highlight_color, int count, bool is_square) {

    int screen_height = 40;
    printf("\e[3H");
    for (int row = 0; row < screen_height; row++) {
        // printf("    ");
        for (int col = 0; col < w; col++) {
            bool highlight = false;
            for (int i = 0; i < 4; i++) {
                if (highlights[i][0] == row && highlights[i][1] == col) {
                    highlight = true;
                    break;
                }
            }

            if (highlight) {
                printf("%s" "%c" "\e[0m", highlight_color, grid[row][col]);
            } else {
                printf("\e[90m" "%c" "\e[0m", grid[row][col]); // grey
            }
        }
        printf("\n");
    }
    // printf("\e[%d;1H", screen_height+3);
    // printf("count: %d\n", count);
    return 0;
}

int find_squares_v2(char **grid, int w, int h) {
    bool visualize = false;
    if (visualize) {
        printf("\e[?25l"); // hide cursor
        printf("\e[1H\e[1J"); // clear screen
        printf("\n");
        printf("\n");
    }

    int last_drawn_row = -1;
    int last_drawn_col = -1;
    int res = 0;
    for (int row = 0; row < h; row++) {
        for (int col = 0; col < w; col++) {
            if (grid[row][col] != '#') continue;
            int l1 = 0;
            while (l1 < row) {
                int right_col = col + l1;
                if (right_col >= w) break;
                int l2 = 0;
                while (l2 < col) {
                    int left_col = col - 1 - l2;
                    int top_row = row - 1 - l1 - l2;
                    if (left_col < 0 || top_row < 0) break;
                    int at [4][2];
                    at[0][0] = row;
                    at[0][1] = col;

                    at[1][0] = row - 1 - l2;
                    at[1][1] = right_col;

                    at[2][0] = top_row;
                    at[2][1] = col - 1 + l1 - l2;

                    at[3][0] = row - l1;
                    at[3][1] = left_col;

                    char highlight_color[10] = "";
                    int sleep_us = 50000;
                    bool is_square = false;

                    if (grid[row - 1 - l2][right_col] == '#'         // right corner
                            && grid[top_row][col - 1 + l1 - l2] == '#'   // top corner 
                            && grid[row - l1][left_col] == '#'   // left corner 
                   ) {
                        is_square = true;
                        strcpy(highlight_color, "\e[46;30m");
                        sleep_us = 500000;
                        res++;
                    }

                    if (visualize) {
                        if (is_square || row != last_drawn_row && col != last_drawn_col) {
                            print_grid(grid, w, h, row, col, at, highlight_color, res, is_square);
                            usleep(sleep_us);

                            last_drawn_row = row;
                            last_drawn_col = col;
                        }
                    }

                    l2++;
                }

                l1++;
            }
        }
    }
    return res;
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

int main() {
    char *contents = (char*)malloc(1);
    contents = read_file("../inputs/day3.txt", contents);

    char *line = strtok(strdup(contents), "\n");
    int num_rows = 0;
    int num_cols = strlen(line);
    while (line != NULL) {
        num_rows++;
        line = strtok(NULL, "\n");
    }

    char **grid = (char**)malloc(num_rows * sizeof(char*));

    line = strtok(strdup(contents), "\n");

    int row = 0;
    while (line != NULL) {
        grid[row] = (char*)malloc(num_cols * sizeof(char) + 1);
        memcpy(grid[row], line, num_cols);
        line = strtok(NULL, "\n");
        row++;
    }
    printf("part1: %d\n", find_squares(grid, num_cols, num_rows));
    printf("part2: %d\n", find_squares_v2(grid, num_cols, num_rows));
}

// echo day3.c | entr -s 'gcc day3.c -o out/day3 && ./out/day3'
