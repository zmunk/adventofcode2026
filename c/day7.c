#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include <math.h>
#include "day7_attempt1.c"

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

void print_matrix_v2(int **mat, int *col, int w, int h, int *rows, int num_rows) {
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

    // target_rows = realloc(target_rows, (len + 1) * sizeof(int));
    // target_rows[len++) = val;
    // target_rows[*num_target_rows] = -1;

    bool verbose = false;
    // if (target_col == 813)
    //     verbose = true;

    if (verbose) printf("DEBUG 2000\n");

    for (int i = 0; i < mat_h; i++) {
        if (verbose) printf("DEBUG i: %d, target_col: %d\n", i, target_col);
        if (mat[i][target_col] == 0) continue;
        if (verbose) printf("DEBUG 2011\n");
        target_rows = realloc(target_rows, (len + 1) * sizeof(int));
        if (verbose) printf("DEBUG 2012\n");
        target_rows[len++] = i;
        if (verbose) printf("DEBUG 2013\n");
        // target_rows = realloc(target_rows, (*num_target_rows + 2) * sizeof(int));
        // target_rows[(*num_target_rows)++] = i;
        // target_rows[*num_target_rows] = -1;
        if (verbose) printf("DEBUG 2010\n");
    }

    if (verbose) printf("DEBUG 2020\n");
    *num_target_rows = len;
    return target_rows;
}

void print_column_labels(char **col_names, int num_cols) {
    for (int i = 0; i < num_cols; i++)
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


int expand_matrix(int **mat, const int w, const int h) {
    int new_w = 2 * w;
    for (int i = 0; i < h; i++) {
        mat[i] = realloc(mat[i], new_w * sizeof(int));
        // for each row, realloc size to xmat_wmax, set new positions to 0
        for (int j = w; j < new_w; j++)
            mat[i][j] = 0;
    }
    return new_w;
}

typedef struct LocationDescriptionV2 {
    char *key;
    enum LocationType type;
    void* val;          // possible values: Coordinates, Intermediate, Relative
} LocationDescriptionV2;

char *get_location_desc_type_v2(LocationDescriptionV2 *desc) {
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

void debug_location_info_v2(LocationDescriptionV2 *desc) {
    switch (desc->type) {
        case (COORDS):
            print_coords(desc->val);
            break;
        case (INTERM):
            print_interm(desc->val);
            break;
        case (RELATIVE):
            print_relative(desc->val);
            break;
        case (EXTRAP):
            print_extrap(desc->val);
            break;
    }
}
LocationDescriptionV2 *create_coords_location_desc_v2(char *key, int x, int y) {
    LocationDescriptionV2 *info = malloc(sizeof(LocationDescriptionV2));

    Coordinates *coords = malloc(sizeof(Coordinates));
    coords->x = x;
    coords->y = y;

    info->key = strdup(key);
    info->type = COORDS;
    info->val = (void *)coords;

    return info;
}
            // locations[(*len)++] = create_relative_location_desc(ref, dx, dy);
// create_interm_location_desc

LocationDescriptionV2 *create_interm_location_desc_v2(char *key, char *a, char *b) {
    LocationDescriptionV2 *info = malloc(sizeof(LocationDescriptionV2));

    Intermediate *interm = malloc(sizeof(Intermediate));
    interm->a = strdup(a);
    interm->b = strdup(b);

    info->key = strdup(key);
    info->type = INTERM;
    info->val = (void *)interm;

    return info;
}

LocationDescriptionV2 *create_relative_location_desc_v2(char *key, char *ref, int dx, int dy) {
    LocationDescriptionV2 *info = malloc(sizeof(LocationDescriptionV2));

    Relative *rel = malloc(sizeof(Relative));
    rel->dx = dx;
    rel->dy = dy;
    rel->ref = strdup(ref);

    info->key = strdup(key);
    info->type = RELATIVE;
    info->val = (void *)rel;

    return info;
}

void free_location_description_v2(void *val) {
    LocationDescriptionV2 *desc = val;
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

LocationDescriptionV2 **get_locations_v3(char *inp, int *len, bool verbose) {
    LocationDescriptionV2 **locations = malloc(0);

    int i = 0;
    int line_num = 0;
    while (inp[i] != '\0') {
        char *loc = malloc(0);

        i += parse(&(inp[i]), &loc, " ");
        i += parse_literal(&(inp[i]), " is ");

        if (verbose) printf("loc: %s\n", loc);

        // 'at <x>,<y>\n'
        if (inp[i] == 'a') {
            // if (verbose) printf("DEBUG ('a')\n");

            i += parse_literal(&(inp[i]), "at ");
            int x, y;
            i += parse_int(&(inp[i]), &x, ",");
            i++;
            i += parse_int(&(inp[i]), &y, "\n");

            locations = realloc(locations, (*len + 1) * sizeof(LocationDescriptionV2*));
            locations[(*len)++] = create_coords_location_desc_v2(loc, x, y);
            // LocationDescriptionV2 *info = create_coords_location_desc(x, y);
            // add_row(locations, loc, info);

            if (verbose) printf("Location %s: Coords(%d, %d)\n", loc, x, y);
        }

        // 'between <a> and <b>
        else if (inp[i] == 'b') {

            // if (verbose) printf("DEBUG ('b')\n");

            char *a = malloc(0);
            char *b = malloc(0);

            // if (verbose) printf("DEBUG 100\n");

            i += parse_literal(&(inp[i]), "between ");
            i += parse(&(inp[i]), &a, " ");
            i += parse_literal(&(inp[i]), " and ");
            i += parse(&(inp[i]), &b, "\n");

            // if (verbose) printf("DEBUG 200\n");

            // a -> loc -> b
            locations = realloc(locations, ((*len) + 1) * sizeof(LocationDescriptionV2*));
            locations[(*len)++] = create_interm_location_desc_v2(loc, a, b);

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

            locations = realloc(locations, ((*len) + 1) * sizeof(LocationDescriptionV2*));
            locations[(*len)++] = create_relative_location_desc_v2(loc, ref, dx, dy);

            if (verbose) printf("Location %s: Relative(%d, %d) from %s\n", loc, dx, dy, ref);
        }
        i += parse_literal(&(inp[i]), "\n");

        // hashmap_set(locations, loc, info);
        free(loc);

        line_num++;
    }
    return locations;

}


int main() {
    char *contents = read_file("../inputs/day7.txt");
    // TODO: change locations into a list of instructions
    // BUG: currently each node can hold a max of 1 instruction
    int locations_len = 0;
    LocationDescriptionV2 **locations = get_locations_v3(contents, &locations_len, false);
    // HashMap locations = get_locations(contents, false);
    free(contents);

    // HashMapV2 locations = get_locations_v2(contents, false);
    // free_hashmap_v2(locations);

    // matrix for location equivalence equations
    int xmat_w = 2; // starting width: 2
    int xmat_h = 0; // starting height: 0

    // output col for x-coordinates, it's length is xmat_h
    int *xcol = malloc(0);

    // xmat is a pointer to a dynamically allocated list of pointers
    //   each of which point to a dynamically allocated list of integers
    //   each row: int *
    int **xmat = malloc(0);

    // /* expand xmat w */
    // int new_w = 2 * xmat_w;
    // for (int i = 0; i < xmat_h; i++) {
    //     xmat[i] = realloc(xmat[i], new_w * sizeof(int));
    //     // for each row, realloc size to xmat_wmax, set new positions to 0
    //     for (int j = xmat_w; j < new_w; j++)
    //         xmat[i][j] = 0;
    // }
    // xmat_w = new_w;

    // /* add row to xmat */
    // int *new_row = calloc(0, xmat_w * sizeof(int));
    // assert(xmat = realloc(xmat, (xmat_h + 1) * sizeof(int*)));
    // assert(xcol = realloc(xcol, (xmat_h + 1) * sizeof(int)));
    // xmat[xmat_h] = new_row;
    // xcol[xmat_h] = 0;
    // xmat_h++;

    // map [node key] -> column index;
    HashMap col_indices = new_hashmap();
    int num_cols = 0;
    char **col_names = malloc(0);


    // int *col_index = malloc(sizeof(int));
    // *col_index = 0;
    // hashmap_set(col_indices, "BHQB", col_index, free);

    // assert(hashmap_get(col_indices, "BHQB"));
    // int *tmp = (int*)hashmap_get(col_indices, "BHQB");
    // const char key[10] = "BHQB";
    // int entry_index = hash(key) % HASHMAP_SIZE;
    // printf("entry_index: %d\n", entry_index);
    // HNode *node = col_indices[entry_index];
    // HNode *node;

    // /* print cell widths */
    // printf("cell_widths: [ ");
    // for (int j = 0; j < xmat_w; j++) {
    //     printf("%d ", cell_widths[j]);
    // }
    // printf("]\n");

    // /* print xmat */
    // for (int i = 0; i < xmat_h; i++) {
    //     printf("[ ");
    //     for (int j = 0; j < xmat_w; j++) {
    //         printf("%*d ", cell_widths[j], xmat[i][j]);
    //     }
    //     printf("] = [ ");
    //     printf("%*d ", xcol_cell_width, xcol[i]);
    //     printf("]\n");
    // }

    // /* free xmat, xcol */
    // for (int i = 0; i < xmat_h; i++)
    //     free(xmat[i]);
    // free(xmat);
    // free(xcol);


    /* hashmap usage */
    // HashMap map = new_hashmap();
    // hashmap_set(map, "key", val);
    // free_hashmap(locations, free_location_description);
    /***/


    // LocationDescriptionV2 *node;
    // printf("locations_len: %d\n", locations_len);
    // return 0;
    for (int i = 0; i < locations_len; i++) {
        // node = locations[i];

        // char *key = node->key;
        // printf("key: %s\n", key);
        LocationDescriptionV2 *desc = locations[i];
        char *key = desc->key;

        // printf("[%s]: ", key);
        // debug_location_info_v2(desc);
        // printf("\n");

        switch (desc->type) {
            case (COORDS):
                {
                    Coordinates *coords = desc->val;

                    int col = get_column_index(
                            col_indices, (const char *)key, &num_cols, &col_names);

                    // print_matrix(xmat, xcol, xmat_w, xmat_h);
                    // for (int i = 0; i < num_cols; i++)
                    //     printf("%d: %s\n", i, col_names[i]);
                    // printf("\n");

                    while (col >= xmat_w)
                        xmat_w = expand_matrix(xmat, xmat_w, xmat_h);

                    int *new_row = add_matrix_row(&xmat, &xcol, xmat_w, &xmat_h);
                    xcol[xmat_h - 1] = coords->x;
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

                    // print_matrix(xmat, xcol, xmat_w, xmat_h);
                    // print_column_labels(col_names, num_cols);

                    while (key_ind >= xmat_w || a_ind >= xmat_w || b_ind >= xmat_w)
                        xmat_w = expand_matrix(xmat, xmat_w, xmat_h);

                    // print_matrix(xmat, xcol, xmat_w, xmat_h);
                    // print_column_labels(col_names, num_cols);

                    assert(xmat);
                    int *new_row = add_matrix_row(&xmat, &xcol, xmat_w, &xmat_h);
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

                    while (key_ind >= xmat_w || ref_ind >= xmat_w)
                        xmat_w = expand_matrix(xmat, xmat_w, xmat_h);

                    int *new_row = add_matrix_row(&xmat, &xcol, xmat_w, &xmat_h);
                    new_row[key_ind] = 1;
                    new_row[ref_ind] = -1;

                    xcol[xmat_h - 1] = rel->dx;

                    break;
                }

            default:
                printf("Not implemented: %s\n", get_location_desc_type_v2(desc));
                exit(1);
        }

        // if (num_cols > 100)
         //   break;

        // print_matrix(xmat, xcol, xmat_w, xmat_h);
        // for (int i = 0; i < num_cols; i++)
        //     printf("%d: %s\n", i, col_names[i]);
        // printf("\n");

    }

    // for (int i = 0; i < xmat_h; i++) {
    //     printf("%d\n", xmat[i][0]);
    // }
    printf("%d\n", xmat[542][0]);
    // for (int i = 0; i < xmat_h; i++) {
    //     if (xmat[i][0] != 0)
    //         printf("i: %d\n", i);
    // }
    // return 0;

    // int target_col = 0;

    // printf("====== Col %d =====\n", target_col);
    // int num_target_rows = 0;
    // int *target_rows = get_target_rows(&num_target_rows, target_col, (const int **)xmat, xmat_h);

    // printf("num_target_rows: %d\n", num_target_rows);
    // for (int i = 0; i < num_target_rows; i++) {
    //     printf("%d\n", target_rows[i]);
    // }

    // printf("\n");
    // print_matrix_v2(xmat, xcol, 10, xmat_h, target_rows, num_target_rows);
    //
    // {
    //     int lead_row = 0;
    //     while (xmat[lead_row][target_col] == 0)
    //         lead_row++;
    //     // printf("lead_row: %d\n", lead_row);
    //
    //     for (int i = 0; i < num_target_rows; i++) {
    //         if (target_rows[i] == lead_row) continue;
    //         int elim_row = target_rows[i];
    //         int lead_coef = xmat[lead_row][target_col];
    //         int elim_coef = xmat[elim_row][target_col];
    //         for (int j = 0; j < xmat_w; j++) {
    //             long result = xmat[elim_row][j] * lead_coef - xmat[lead_row][j] * elim_coef;
    //             assert(result >= INT_MIN && result <= INT_MAX);
    //             xmat[elim_row][j] = result;
    //         }
    //     }
    //
    // }
    //
    // printf("\n");
    // print_matrix_v2(xmat, xcol, 10, xmat_h, target_rows, num_target_rows);
    // free(target_rows);

    /********************/


    int target_col = 0;

    int xmat_display_w = 20;

    // printf("num_target_rows: %d\n", num_target_rows);
    // printf("xmat_h: %d\n", xmat_h);
    printf("xmat dim: (%d, %d)\n", xmat_w, xmat_h);
    // printf("%d\n", xmat[542][813]);
    printf("num_cols: %d\n", num_cols);
    // return 0;

    // print column 813
    printf("col(%d): [", target_col);
    for (int i = 0; i < xmat_h; i++) {
        printf("%d ", xmat[i][target_col]);
    }
    printf(" ]\n");
    // return 0;

    bool success = true;
    bool verbose = true;
    while (target_col < num_cols && target_col < xmat_h) {
    // while (target_col < 10) {

        int col = 813;
        printf("col(%d): [", col);
        for (int i = 0; i < xmat_h; i++) {
            printf("%d ", xmat[i][col]);
        }
        printf(" ]\n");

        verbose = false;
        if (target_col == 813 - 1) {
            print_matrix(xmat, xcol, xmat_w, xmat_h);
            return 0;
            verbose = true;

            // TODO: print column 813
            //
            int col = target_col - 1;
            printf("col(%d): [", col);
            for (int i = 0; i < xmat_h; i++) {
                printf("%d ", xmat[i][col]);
            }
            printf(" ]\n");

            // TODO: print column 813
            printf("col(%d): [", target_col);
            for (int i = 0; i < xmat_h; i++) {
                printf("%d ", xmat[i][target_col]);
            }
            printf(" ]\n");
            //



        }

        // target_col++;
        if (verbose) printf("\n====== Col %d =====\n", target_col);
        if (verbose) printf("DEBUG 1000\n");
        int num_target_rows = 0;


        // if (verbose) printf("%d\n", xmat[542][813]);

        int *target_rows = get_target_rows(&num_target_rows, target_col, (const int **)xmat, xmat_h);
        if (verbose) {
            printf("DEBUG 1010\n");
            printf("\n");
            print_matrix_v2(xmat, xcol, xmat_display_w, xmat_h, target_rows, num_target_rows);
        }

        if (verbose) printf("DEBUG 1020\n");
        // find first row that is all zeros up to target_col
        // and nonzero at target_col
        int lead_row = -1;
        for (int i = 0; i < num_target_rows; i++) {
            int row = target_rows[i];
            bool skip = false;
            for (int j = 0; j < target_col; j++) {
                if (xmat[row][j] == 0) continue;
                skip = true;
                break;
            }
            if (!skip && xmat[row][target_col] != 0) {
                lead_row = row;
                break;
            }
            row++;
        }
        if (verbose) printf("\nlead_row: %d\n", lead_row);
        if (lead_row == -1) {
            if (verbose) printf("Failed to find lead_row, skipping target col %d\n", target_col);
            target_col++;
            continue;
            // printf("target_col: %d\n", target_col);
            // success = false;
            // break;
        }
        assert(lead_row != -1);

        for (int i = 0; i < num_target_rows; i++) {
            if (target_rows[i] == lead_row) continue;
            int elim_row = target_rows[i];
            int lead_coef = xmat[lead_row][target_col];
            int elim_coef = xmat[elim_row][target_col];
            for (int j = 0; j < xmat_w; j++) {
                long result = (long) xmat[elim_row][j] * lead_coef - (long) xmat[lead_row][j] * elim_coef;
                assert(result >= INT_MIN && result <= INT_MAX);
                if (elim_row == 542 && j == 813) {
                    printf("====\n");
                    exit(1);
                }
                xmat[elim_row][j] = result;
            }
        }

        if (verbose) {
            printf("\n");
            print_matrix_v2(xmat, xcol, xmat_display_w, xmat_h, target_rows, num_target_rows);
        }
        free(target_rows);

        // printf("\n");
        // print_matrix(xmat, xcol, 10, 10);
        // printf("\n");
        //
        // printf("SWAPPING ROWS %d <-> %d\n", target_col, lead_row);

        // swap lead_row and row with index target_col
        int *tmp = xmat[target_col];
        xmat[target_col] = xmat[lead_row];
        xmat[lead_row] = tmp;

        // TODO: swap the rows in xcol too

        if (verbose) {
            printf("\n");
            print_matrix(xmat, xcol, 80, 40);
            printf("\n");
        }

        target_col++;
    }

    if (verbose) {
        print_matrix(xmat, xcol, 10, 10);

        printf("num_cols: %d\n", num_cols);
        
        // print target_col
        printf("col(%d): [", target_col);
        for (int i = 0; i < xmat_h; i++) {
            printf("%d ", xmat[i][target_col]);
        }
        printf(" ]\n");

        printf("col(%d): [", target_col+1);
        for (int i = 0; i < xmat_h; i++) {
            printf("%d ", xmat[i][target_col+1]);
        }
        printf(" ]\n");

        /* print col labels */
        for (int i = 0; i < 80; i++)
        // for (int i = 0; i < num_cols; i++)
            printf("%d: %s\n", i, col_names[i]);
        /***/
    }

    int col = get_column_index(
            col_indices, "X", &num_cols, &col_names);
    printf("col: %d\n", col);
    printf("col(%d): [", col);
    for (int i = 0; i < xmat_h; i++) {
        printf("%d ", xmat[i][col]);
    }
    printf(" ]\n");

    // int row_a = 0;
    // int row_b = 275;
    // int col_a = 0;

    // row_a -> leading row for col a
    // a -> value at (row_a, col_a)
    // row_b -> row with non-zero value in col a
    // b -> value at (row_b, col_a)
    //
    // replace row_b with row_b * a - row_a * b

    // int a = xmat[row_a][col_a];
    // int b = xmat[row_b][col_a];
    // for (int j = 0; j < xmat_w; j++) {
    //     xmat[row_b][j] = xmat[row_b][j] * a - xmat[row_a][j] * b;
    // }

    // return 0;
    //
    // printf("\n");
    // print_matrix_v2(xmat, xcol, 10, xmat_h, target_rows, num_target_rows);
    //
    // /* column 2 */
    // // int num_target_rows = 0;
    // // target_rows = get_target_rows(&num_target_rows, (const int **)xmat, xmat_h);
    // printf("num_target_rows: %d\n", num_target_rows);
    // for (int i = 0; i < num_target_rows; i++) {
    //     printf("%d\n", target_rows[i]);
    // }
    // printf("\n");
    // print_matrix_v2(xmat, xcol, 10, xmat_h, target_rows, num_target_rows);
    //
    // int lead_row = 275;
    // for (int i = 0; i < num_target_rows; i++) {
    //     int elim_row = target_rows[i];
    //     // printf("elim_row: %d\n", elim_row);
    //     if (elim_row == lead_row) continue;
    //     int target_col = 1;
    //     int lead_coef = xmat[lead_row][target_col];
    //     int elim_coef = xmat[elim_row][target_col];
    //     for (int j = 0; j < xmat_w; j++) {
    //         long result = xmat[elim_row][j] * lead_coef - xmat[lead_row][j] * elim_coef;
    //         assert(result >= INT_MIN && result <= INT_MAX);
    //         xmat[elim_row][j] = result;
    //     }
    // }
    // printf("----\n");
    // free(target_rows);
    //
    // printf("\n");
    //
    // print_matrix_v2(xmat, xcol, 10, xmat_h, target_rows, num_target_rows);


    // int target_col = 2;
    // //find first row with nonzero value in target_col
    // {
    //     int lead_row = 0;
    //     while (xmat[lead_row][target_col] == 0)
    //         lead_row++;
    //     printf("lead_row: %d\n", lead_row);
    // }
    //
    // int *columns = malloc((2 + 1) * sizeof(int));
    // columns[0] = 0;
    // columns[1] = 275;
    // columns[2] = -1; // terminate
                     //
    // free(target_rows);

    /* print col labels */
    // for (int i = 0; i < num_cols; i++)
    //     printf("%d: %s\n", i, col_names[i]);
    /***/

    /* free col_names */
    for (int i = 0; i < num_cols; i++)
        free(col_names[i]);
    free(col_names);
    /***/

    /* free col_indices */
    free_hashmap(col_indices, free);

    // free_hashmap(locations, free_location_description);

    /* free locations */
    for (int i = 0; i < locations_len; i++)
        free_location_description_v2(locations[i]);
    free(locations);

    return 0;
}
