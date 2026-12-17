#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include <math.h>
#include "lib/hash-v2.c"
#include "lib/read-v1.c"
#include "lib/parser-v1.c"

enum LocationType { COORDS, INTERM, RELATIVE, EXTRAP };

typedef
struct Coordinates {
    int x;
    int y;
} Coordinates;

typedef
struct Intermediate {
    char *a;
    char *b;
} Intermediate;

typedef
struct Relative {
    char *ref;
    int dx;
    int dy;
} Relative;

int num_digits(int n) {
    bool debugging = false;
    if (debugging) printf("width(%d): ", n);
    int res = 1;

    if (n < 0) {
        n *= -1;
        res++;
    }

    while (n > 10) {
        n /= 10;
        res++;
    }

    if (debugging) printf("%d\n", res);

    return res;
}

void print_matrix(int **mat, int *col, int w, int h) {
    /* compute cell widths for matrix printing */
    int *cell_widths = calloc(w, sizeof(int));
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            int w = num_digits(mat[i][j]);
            if (cell_widths[j] == 0 || w > cell_widths[j]) {
                cell_widths[j] = w;
            }
        }
    }

    /* compute col cell width for printing col */
    int col_cell_width = 0;
    for (int i = 0; i < h; i++) {
        int w = num_digits(col[i]);
        if (col_cell_width == 0 || w > col_cell_width) {
            col_cell_width = w;
        }
    }

    static char grey[] = "\e[90m";
    static char reset[] = "\e[0m";

    for (int i = 0; i < h; i++) {
        printf("[ ");
        for (int j = 0; j < w; j++) {
            if (mat[i][j] == 0) {
                printf("%s" "%*d " "%s", grey, cell_widths[j], mat[i][j], reset);
            } else {
                printf("%*d ", cell_widths[j], mat[i][j]);
            }
        }
        printf("] = [ ");
        if (col[i] == 0) {
            printf("%s" "%*d " "%s", grey, col_cell_width, col[i], reset);
        } else {
            printf("%*d ", col_cell_width, col[i]);
        }
        printf("]\n");
    }

    free(cell_widths);
}

void print_matrix_rows(int **mat, int *col, int w, int h, int *rows, int num_rows) {
    /* compute cell widths for matrix printing */
    int *cell_widths = calloc(w, sizeof(int));
    for (int i = 0; i < h; i++) {

        for (int j = 0; j < w; j++) {
            int w = num_digits(mat[i][j]);
            if (cell_widths[j] == 0 || w > cell_widths[j]) {
                cell_widths[j] = w;
            }
        }
    }

    /* compute col cell width for printing col */
    int col_cell_width = 0;
    for (int i = 0; i < h; i++) {
        int w = num_digits(col[i]);
        if (col_cell_width == 0 || w > col_cell_width) {
            col_cell_width = w;
        }
    }

    static char grey[] = "\e[90m";
    static char reset[] = "\e[0m";

    for (int i = 0; i < num_rows; i++) {
        int row = rows[i];
        printf("%*d) [ ", 3, row);

        for (int j = 0; j < w; j++) {
            if (mat[row][j] == 0) {
                printf("%s" "%*d " "%s", grey, cell_widths[j], mat[row][j], reset);
            } else {
                printf("%*d ", cell_widths[j], mat[row][j]);
            }
        }
        printf("] = [ ");
        if (col[row] == 0) {
            printf("%s" "%*d " "%s", grey, col_cell_width, col[row], reset);
        } else {
            printf("%*d ", col_cell_width, col[row]);
        }
        printf("]\n");
    }

    // printf("DEBUG 2\n");
    free(cell_widths);
}

int *get_target_rows(int *num_target_rows, const int target_col, const int **mat, const int mat_h) {
    int len = 0;
    int *target_rows = malloc(0);

    for (int i = 0; i < mat_h; i++) {
        if (mat[i][target_col] == 0) continue;
        target_rows = realloc(target_rows, (len + 1) * sizeof(int));
        target_rows[len++] = i;
    }

    *num_target_rows = len;
    return target_rows;
}

void print_row(int *row, int len) {
    printf("[ ");
    for (int i = 0; i < len; i++)
        printf("%d ", row[i]);
    printf("]\n");
}

void print_col(int **mat, int col, int len) {
    printf("[ ");
    for (int i = 0; i < len; i++)
        printf("%d ", mat[i][col]);
    printf("]\n");
}

void print_column_labels(char **col_names, int mat_w) {
    for (int i = 0; i < mat_w; i++)
        printf("%d: %s\n", i, col_names[i]);
    printf("\n");
}

int get_column_index(const HashMap col_indices, const char *key, int *max_col_index, char ***col_names) {
    int *col_index;
    if (!(col_index = (int*)hashmap_get(col_indices, key))) {
        col_index = malloc(sizeof(int));
        *col_index = (*max_col_index)++;
        hashmap_set(col_indices, key, col_index, free);
        *col_names = realloc(*col_names, *max_col_index * sizeof(char*));
        (*col_names)[*max_col_index - 1] = strdup(key);
    }
    return *col_index;
}

int *add_matrix_row(int ***mat, int **col, const int w, int *h) {
    int *new_row = calloc(w, sizeof(int));
    assert(*mat = realloc(*mat, (*h + 1) * sizeof(int*)));
    assert(*col = realloc(*col, (*h + 1) * sizeof(int)));
    (*mat)[*h] = new_row;
    (*col)[*h] = 0;
    (*h)++;
    return new_row;
}

void free_matrix(int **mat, const int h) {
    for (int i = 0; i < h; i++)
        free(mat[i]);
    free(mat);
}

int expand_matrix(int **mat, const int w, const int h) {
    int new_w = 2 * w;
    for (int i = 0; i < h; i++) {
        mat[i] = realloc(mat[i], new_w * sizeof(int));
        // for each row, realloc size to mat_wmax, set new positions to 0
        for (int j = w; j < new_w; j++)
            mat[i][j] = 0;
    }
    return new_w;
}

void reduce_row(int *row, const int w, int *col_val) {
    while (true) {
        for (int i = 0; i < w; i++) {
            if (row[i] % 2 == 0) continue;
            return;
        }
        if (*col_val % 2 != 0)
            return ;
        for (int i = 0; i < w; i++)
            row[i] /= 2;
        (*col_val) /= 2;
    }
}

typedef struct Location {
    char *key;
    enum LocationType type;
    void* val;          // possible values: Coordinates, Intermediate, Relative
} Location;

char *fmt_location_type(Location *desc) {
    static char res[10];
    switch (desc->type) {
        case (COORDS):
            strcpy(res, "coords");
            break;
        case (INTERM):
            strcpy(res, "interm");
            break;
        case (RELATIVE):
            strcpy(res, "relative");
            break;
        case (EXTRAP):
            strcpy(res, "extrap");
            break;
    }
    return res;
}

Location *create_coords_location(char *key, int x, int y) {
    Location *info = malloc(sizeof(Location));

    Coordinates *coords = malloc(sizeof(Coordinates));
    coords->x = x;
    coords->y = y;

    info->key = strdup(key);
    info->type = COORDS;
    info->val = (void *)coords;

    return info;
}

Location *create_interm_location(char *key, char *a, char *b) {
    Location *info = malloc(sizeof(Location));

    Intermediate *interm = malloc(sizeof(Intermediate));
    interm->a = strdup(a);
    interm->b = strdup(b);

    info->key = strdup(key);
    info->type = INTERM;
    info->val = (void *)interm;

    return info;
}

Location *create_relative_location(char *key, char *ref, int dx, int dy) {
    Location *info = malloc(sizeof(Location));

    Relative *rel = malloc(sizeof(Relative));
    rel->dx = dx;
    rel->dy = dy;
    rel->ref = strdup(ref);

    info->key = strdup(key);
    info->type = RELATIVE;
    info->val = (void *)rel;

    return info;
}

void free_location(void *val) {
    Location *desc = val;
    switch (desc->type) {
        case (COORDS):
            break;
        case (INTERM):
            free(((Intermediate *)(desc->val))->a);
            free(((Intermediate *)(desc->val))->b);
            break;
        case (RELATIVE):
            free(((Relative *)(desc->val))->ref);
            break;
        default:
            printf("Invalid state: EXTRAP\n");
            exit(1);
    }
    free(desc->val);
    free(desc->key);
    free(val);
}

Location **get_locations(char *inp, int *len, bool verbose) {
    Location **locations = malloc(0);

    int i = 0;
    int line_num = 0;
    while (inp[i] != '\0') {
        char *loc = malloc(0);

        i += parse(&(inp[i]), &loc, " ");
        i += parse_literal(&(inp[i]), " is ");

        if (verbose) printf("loc: %s\n", loc);

        // 'at <x>,<y>\n'
        if (inp[i] == 'a') {
            i += parse_literal(&(inp[i]), "at ");

            int x, y;
            i += parse_int(&(inp[i]), &x, ",");
            i++;
            i += parse_int(&(inp[i]), &y, "\n");

            locations = realloc(locations, (*len + 1) * sizeof(Location*));
            locations[(*len)++] = create_coords_location(loc, x, y);

            if (verbose) printf("Location %s: Coords(%d, %d)\n", loc, x, y);
        }

        // 'between <a> and <b>
        else if (inp[i] == 'b') {

            char *a = malloc(0);
            char *b = malloc(0);

            i += parse_literal(&(inp[i]), "between ");
            i += parse(&(inp[i]), &a, " ");
            i += parse_literal(&(inp[i]), " and ");
            i += parse(&(inp[i]), &b, "\n");

            // a -> loc -> b
            locations = realloc(locations, ((*len) + 1) * sizeof(Location*));
            locations[(*len)++] = create_interm_location(loc, a, b);

            if (verbose) printf("Location %s: Between(%s, %s)\n", loc, a, b);
        }

        // '+/-<x>,+/-<y> from <a>'
        else {
            assert(inp[i] == '+' || inp[i] == '-');

            int dx, dy;
            char *ref = malloc(0);

            i += parse_int(&(inp[i]), &dx, ",");
            i++;
            i += parse_int(&(inp[i]), &dy, " ");
            i += parse_literal(&(inp[i]), " from ");
            i += parse(&(inp[i]), &ref, "\n");

            locations = realloc(locations, ((*len) + 1) * sizeof(Location*));
            locations[(*len)++] = create_relative_location(loc, ref, dx, dy);

            if (verbose) printf("Location %s: Relative(%d, %d) from %s\n", loc, dx, dy, ref);
        }
        i += parse_literal(&(inp[i]), "\n");

        // hashmap_set(locations, loc, info);
        free(loc);

        line_num++;
    }
    return locations;

}

enum Dimension { X, Y };


int get_coord(char *key, enum Dimension dim, char *contents, bool verbose) {
    int locations_len = 0;
    Location **locations = get_locations(contents, &locations_len, false);

    // matrix for location equivalence equations
    int mat_w = 2; // starting width: 2
    int mat_h = 0; // starting height: 0

    // output col for x-coordinates, it's length is mat_h
    int *yvec = malloc(0);

    // mat is a pointer to a dynamically allocated list of pointers
    //   each of which point to a dynamically allocated list of integers
    //   each row: int *
    int **mat = malloc(0);

    // map [node key] -> column index;
    HashMap col_indices = new_hashmap();
    int num_cols = 0;
    char **col_names = malloc(0);

    for (int i = 0; i < locations_len; i++) {
        Location *desc = locations[i];
        char *key = desc->key;
        switch (desc->type) {
            case (COORDS):
                {
                    Coordinates *coords = desc->val;
                    int col = get_column_index(
                            col_indices, (const char *)key, &num_cols, &col_names);
                    while (col >= mat_w)
                        mat_w = expand_matrix(mat, mat_w, mat_h);
                    int *new_row = add_matrix_row(&mat, &yvec, mat_w, &mat_h);
                    if (dim == X)
                        yvec[mat_h - 1] = coords->x;
                    else
                        yvec[mat_h - 1] = coords->y;
                    new_row[col] = 1;
                    break;
                }
            case (INTERM):
                {
                    Intermediate *interm = (Intermediate *)desc->val;
                    int key_ind = get_column_index(
                            col_indices, (const char *)key, &num_cols, &col_names);
                    int a_ind = get_column_index(
                            col_indices, (const char *)interm->a, &num_cols, &col_names);
                    int b_ind = get_column_index(
                            col_indices, (const char *)interm->b, &num_cols, &col_names);
                    while (key_ind >= mat_w || a_ind >= mat_w || b_ind >= mat_w)
                        mat_w = expand_matrix(mat, mat_w, mat_h);
                    assert(mat);
                    int *new_row = add_matrix_row(&mat, &yvec, mat_w, &mat_h);
                    new_row[key_ind] = 2;
                    new_row[a_ind] = -1;
                    new_row[b_ind] = -1;
                    break;
                }
            case (RELATIVE):
                {
                    Relative *rel = desc->val;
                    int key_ind = get_column_index(
                            col_indices, (const char *)key, &num_cols, &col_names);
                    int ref_ind = get_column_index(
                            col_indices, (const char *)rel->ref, &num_cols, &col_names);
                    while (key_ind >= mat_w || ref_ind >= mat_w)
                        mat_w = expand_matrix(mat, mat_w, mat_h);
                    int *new_row = add_matrix_row(&mat, &yvec, mat_w, &mat_h);
                    new_row[key_ind] = 1;
                    new_row[ref_ind] = -1;
                    if (dim == X)
                        yvec[mat_h - 1] = rel->dx;
                    else
                        yvec[mat_h - 1] = rel->dy;
                    break;
                }
            default:
                printf("Not implemented: %s\n", fmt_location_type(desc));
                exit(1);
        }
    }

    mat_w = num_cols;

    int target_col = 0;
    int target_row = 0;

    int mat_display_w = 20;

    while (target_col < mat_w && target_row < mat_h) {
        int num_target_rows = 0;
        int *target_rows = get_target_rows(&num_target_rows, target_col, (const int **)mat, mat_h);

        // find first row that is all zeros up to target_col
        // and nonzero at target_col
        int lead_row = -1;
        for (int i = 0; i < num_target_rows; i++) {
            int row = target_rows[i];
            bool skip = false;
            for (int j = 0; j < target_col; j++) {
                if (mat[row][j] == 0) continue;
                skip = true;
                break;
            }
            if (!skip && mat[row][target_col] != 0) {
                lead_row = row;
                break;
            }
            row++;
        }

        if (lead_row == -1) {
            target_col++;
            continue;
        }

        for (int i = 0; i < num_target_rows; i++) {
            if (target_rows[i] == lead_row) continue;
            int elim_row = target_rows[i];
            int lead_coef = mat[lead_row][target_col];
            int elim_coef = mat[elim_row][target_col];

            for (int j = 0; j < mat_w; j++) {
                long result = (long) mat[elim_row][j] * lead_coef - (long) mat[lead_row][j] * elim_coef;
                assert(result >= INT_MIN && result <= INT_MAX);
                mat[elim_row][j] = result;
            }

            // apply same operation on yvec
            {
                long result = (long) yvec[elim_row] * lead_coef - (long) yvec[lead_row] * elim_coef;
                assert(result >= INT_MIN && result <= INT_MAX);
                yvec[elim_row] = result;
            }

            reduce_row(mat[elim_row], mat_w, &yvec[elim_row]);
        }

        free(target_rows);

        // swap lead_row and target_row
        int *tmp = mat[target_row];
        mat[target_row] = mat[lead_row];
        mat[lead_row] = tmp;

        // swap the same rows in yvec
        int t = yvec[target_row];
        yvec[target_row] = yvec[lead_row];
        yvec[lead_row] = t;

        target_col++;
        target_row++;
    }

    int col = get_column_index(
            col_indices, key, &num_cols, &col_names);
    int row = -1;
    for (int i = 0; i < mat_h; i++) {
        if (mat[i][col] != 0) {
            row = i;
            break;
        }
    }

    int res = yvec[row] / mat[row][col];

    /* free col_names */
    for (int i = 0; i < mat_w; i++)
        free(col_names[i]);
    free(col_names);
    /***/

    /* free col_indices */
    free_hashmap(col_indices, free);

    /* free locations */
    for (int i = 0; i < locations_len; i++)
        free_location(locations[i]);
    free(locations);

    free_matrix(mat, mat_h);
    free(yvec);

    return res;
}


int main() {
    char *contents = read_file("../inputs/day7.txt");

    {
        int x = get_coord("SHOVEL", X, contents, true);
        int y = get_coord("SHOVEL", Y, contents, true);
        printf("Part 1: %d,%d\n", x, y);
    }

    int x = get_coord("X", X, contents, false);
    int y = get_coord("X", Y, contents, false);
    printf("Part 2: %d,%d\n", x, y);

    free(contents);
    return 0;
}
