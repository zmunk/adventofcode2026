#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include "lib/number-v1.c"

char **parse_grid(char *inp, int *w, int *h) {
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

    return grid;
}

void free_grid(char **grid, const int h) {
    for (int i = 0; i < h; i++)
        free(grid[i]);
    free(grid);
}

int print_grid(char **grid, int w, int h) {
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

enum Connection { UNKNOWN, UNCONNECTED, CONNECTED };

int find_traces(char **grid, int w, int h) {
    int modified = false;
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            int c = grid[i][j];
            if (c != '.') continue;
            enum Connection above = UNKNOWN;
            enum Connection below = UNKNOWN;
            enum Connection left = UNKNOWN;
            enum Connection right = UNKNOWN;

            int known_count = 0;
            int connected_sides = 0;
            int unconnected_sides = 0;

            if (
                i == 0 ||
                grid[i - 1][j] == '#' ||
                grid[i - 1][j] == 'J' ||
                grid[i - 1][j] == 'L' ||
                grid[i - 1][j] == '-'
            ) {
                above = UNCONNECTED;
                unconnected_sides++;
            } else if (
                grid[i - 1][j] == 'F' ||
                grid[i - 1][j] == '7' ||
                grid[i - 1][j] == '|'

            ) {
                above = CONNECTED;
                connected_sides++;
            } else {
                known_count++;
            }

            if (
                i == h - 1 ||
                grid[i + 1][j] == '#' ||
                grid[i + 1][j] == 'F' ||
                grid[i + 1][j] == '7' ||
                grid[i + 1][j] == '-'
            ) {
                below = UNCONNECTED;
                unconnected_sides++;
            } else if (
                grid[i + 1][j] == 'J' ||
                grid[i + 1][j] == 'L' ||
                grid[i + 1][j] == '|'
            ) {
                below = CONNECTED;
                connected_sides++;
            } else {
                known_count++;
            }

            if (
                j == 0 ||
                grid[i][j - 1] == '#' ||
                grid[i][j - 1] == 'J' ||
                grid[i][j - 1] == '7' ||
                grid[i][j - 1] == '|'
            ) {
                left = UNCONNECTED;
                unconnected_sides++;
            } else if (
                grid[i][j - 1] == 'F' ||
                grid[i][j - 1] == 'L' ||
                grid[i][j - 1] == '-'
            ) {
                left = CONNECTED;
                connected_sides++;
            } else {
                known_count++;
            }

            if (
                j == w - 1 ||
                grid[i][j + 1] == '#' ||
                grid[i][j + 1] == 'F' ||
                grid[i][j + 1] == 'L' ||
                grid[i][j + 1] == '|'

            ) {
                right = UNCONNECTED;
                unconnected_sides++;
            } else if (
                grid[i][j + 1] == 'J' ||
                grid[i][j + 1] == '7' ||
                grid[i][j + 1] == '-'

            ) {
                right = CONNECTED;
                connected_sides++;
            } else {
                known_count++;
            }

            if (right == CONNECTED) {
                if (above == CONNECTED)      grid[i][j] = 'L';
                else if (below == CONNECTED) grid[i][j] = 'F';
                else if (left == CONNECTED)  grid[i][j] = '-';
            } else if (left == CONNECTED) {
                if (above == CONNECTED)      grid[i][j] = 'J';
                else if (below == CONNECTED) grid[i][j] = '7';
            } else if (above == CONNECTED
                    && below == CONNECTED)   grid[i][j] = '|';

            if (right == UNCONNECTED) {
                if (above == UNCONNECTED)      grid[i][j] = '7';
                else if (below == UNCONNECTED) grid[i][j] = 'J';
                else if (left == UNCONNECTED)  grid[i][j] = '|';
            } else if (left == UNCONNECTED) {
                if (above == UNCONNECTED)      grid[i][j] = 'F';
                else if (below == UNCONNECTED) grid[i][j] = 'L';
            } else if (above == UNCONNECTED
                    && below == UNCONNECTED)   grid[i][j] = '-';

            if (grid[i][j] != '.') modified = true;
        }
    }
    return modified;
}

int find_traces_v2(char **grid, int w, int h) {
    int modified = false;
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            int c = grid[i][j];
            if (c != '.') continue;
            enum Connection above = UNKNOWN;
            enum Connection below = UNKNOWN;
            enum Connection left = UNKNOWN;
            enum Connection right = UNKNOWN;

            int known_count = 0;
            int connected_sides = 0;
            int unconnected_sides = 0;

            if (
                i == 0 ||
                grid[i - 1][j] == '#' ||
                grid[i - 1][j] == 'J' ||
                grid[i - 1][j] == 'L' ||
                grid[i - 1][j] == '-'
            ) {
                above = UNCONNECTED;
                unconnected_sides++;
            } else if (
                grid[i - 1][j] == 'F' ||
                grid[i - 1][j] == '7' ||
                grid[i - 1][j] == '|'

            ) {
                above = CONNECTED;
                connected_sides++;
            } else {
                known_count++;
            }

            if (
                i == h - 1 ||
                grid[i + 1][j] == '#' ||
                grid[i + 1][j] == 'F' ||
                grid[i + 1][j] == '7' ||
                grid[i + 1][j] == '-'
            ) {
                below = UNCONNECTED;
                unconnected_sides++;
            } else if (
                grid[i + 1][j] == 'J' ||
                grid[i + 1][j] == 'L' ||
                grid[i + 1][j] == '|'
            ) {
                below = CONNECTED;
                connected_sides++;
            } else {
                known_count++;
            }

            if (
                j == 0 ||
                grid[i][j - 1] == '#' ||
                grid[i][j - 1] == 'J' ||
                grid[i][j - 1] == '7' ||
                grid[i][j - 1] == '|'
            ) {
                left = UNCONNECTED;
                unconnected_sides++;
            } else if (
                grid[i][j - 1] == 'F' ||
                grid[i][j - 1] == 'L' ||
                grid[i][j - 1] == '-'
            ) {
                left = CONNECTED;
                connected_sides++;
            } else {
                known_count++;
            }

            if (
                j == w - 1 ||
                grid[i][j + 1] == '#' ||
                grid[i][j + 1] == 'F' ||
                grid[i][j + 1] == 'L' ||
                grid[i][j + 1] == '|'

            ) {
                right = UNCONNECTED;
                unconnected_sides++;
            } else if (
                grid[i][j + 1] == 'J' ||
                grid[i][j + 1] == '7' ||
                grid[i][j + 1] == '-'

            ) {
                right = CONNECTED;
                connected_sides++;
            } else {
                known_count++;
            }

            if (right == CONNECTED) {
                if (above == CONNECTED)      grid[i][j] = 'L';
                else if (below == CONNECTED) grid[i][j] = 'F';
                else if (left == CONNECTED)  grid[i][j] = '-';
            } else if (left == CONNECTED) {
                if (above == CONNECTED)      grid[i][j] = 'J';
                else if (below == CONNECTED) grid[i][j] = '7';
            } else if (above == CONNECTED
                    && below == CONNECTED)   grid[i][j] = '|';

            if (right == UNCONNECTED) {
                if (above == UNCONNECTED)      grid[i][j] = '7';
                else if (below == UNCONNECTED) grid[i][j] = 'J';
                else if (left == UNCONNECTED)  grid[i][j] = '|';
            } else if (left == UNCONNECTED) {
                if (above == UNCONNECTED)      grid[i][j] = 'F';
                else if (below == UNCONNECTED) grid[i][j] = 'L';
            } else if (above == UNCONNECTED
                    && below == UNCONNECTED)   grid[i][j] = '-';

            if (grid[i][j] != '.') modified = true;
        }
    }
    return modified;
}

void update_print_time(Number *acc, int position_factor, int scalar) {
    Number p = new_number(position_factor);
    Number s = new_number(scalar);
    multiply_into(acc, &p, &s);
    free_number(p);
    free_number(s);
}

// Number 
Number get_print_time(char **grid, int w, int h) {
    Number acc = new_number(0);
    printnln(acc);
    // add_mut(&acc, new_number());
    // long int acc = 0;
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            int c = grid[i][j];
            if (c == '.' || c == '#') continue;
            int position_factor = j * 1000 + i + 1;

            int scalar;
            if (c == '|') scalar = 2;
            else if (c == '-') scalar = 3;
            else if (c == 'F') scalar = 5;
            else if (c == '7') scalar = 7;
            else if (c == 'L') scalar = 11;
            else if (c == 'J') scalar = 13;
            else {
                printf("Invalid c: %c\n", c);
                exit(1);
            }
            // acc += position_factor * scalar
            update_print_time(&acc, position_factor, scalar);
        }
    }
    // printnln(acc);
    // free_number(acc);
    return acc;
}

char *read_file(char filename[], char *contents) {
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

int _main() {
    test_addition();
    test_subtraction();
    test_addition();

    char *sample =
        "F-7\n"
        "|#|\n"
        "L-J\n";

    int w, h;
    char **grid = parse_grid(sample, &w, &h);
    Number p = get_print_time(grid, 3, 3);
    printnln(p);
    assert(strcmp(fmtnum(p), "50104") == 0);
    free_number(p);

    for (int i = 0; i < h; i++)
        free(grid[i]);
    free(grid);

    char *sample2 =
        "...#..\n"
        "......\n"
        "F...F.\n"
        "L..7..\n"
        "......\n"
        "...#..\n";

    char *sample3 = 
        "..........\n"
        ".|.F..|...\n"
        "..|....-..\n"
        "...L.F-..J\n"
        "L...#...-.\n"
        ".....-...|\n"
        "..7#L..|..\n"
        "|.........\n"
        "..||..-.-.\n"
        "..........\n";

    grid = parse_grid(sample3, &w, &h);
    print_grid(grid, w, h);

    int modified = true;
    while (modified) {
        modified = find_traces(grid, w, h);
        printf("modified: %d\n", modified);
        printf("----\n");
        print_grid(grid, w, h);
    }

    // printf("Print time: %ld\n", get_print_time(grid, w, h));

    // free grid
    for (int i = 0; i < h; i++)
        free(grid[i]);
    free(grid);

    char *contents = (char*)malloc(1);
    contents = read_file("../inputs/day9.txt", contents);

    grid = parse_grid(contents, &w, &h);

    free(contents);

    // print_grid(grid, w, h);

    int num_steps = 0;
    modified = true;
    while (modified) {
        modified = find_traces(grid, w, h);
        num_steps++;
        // printf("modified: %d\n", modified);
        // printf("----\n");
        // print_grid(grid, w, h);
    }

    p = get_print_time(grid, w, h);
    printnln(p);
    // assert(strcmp(fmtnum(p), "50104") == 0);
    free_number(p);
    // printf("Print time: %d\n", get_print_time(grid, w, h));
    printf("num_steps: %d\n", num_steps);
    // printf("(%d, %d)\n", w, h);


    // free grid
    for (int i = 0; i < h; i++)
        free(grid[i]);
    free(grid);

}
