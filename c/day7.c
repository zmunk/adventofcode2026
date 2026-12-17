#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include <math.h>
#include "lib/number-v1.c"
#include "day7_attempt1.c"

int num_digits(int n) {
    int res = 1;
    if (n < 0) {
        n *= -1;
        res++;
    }
    while (n > 10) {
        n /= 10;
        res++;
    }
    return res;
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

Number *add_matrix_row(Number ***mat, Number **col, const int w, int *h) {
    Number *new_row = malloc(w * sizeof(Number));
    for (int i = 0; i < w; i++)
        new_row[i] = new_number(0);
    assert(*mat = realloc(*mat, (*h + 1) * sizeof(Number*)));
    assert(*col = realloc(*col, (*h + 1) * sizeof(Number)));
    (*mat)[*h] = new_row;
    (*col)[*h] = 0;
    (*h)++;
    return new_row;
}


int expand_matrix(Number **mat, const int w, const int h) {
    int new_w = 2 * w;
    for (int i = 0; i < h; i++) {
        mat[i] = realloc(mat[i], new_w * sizeof(Number));
        // for each row, realloc size to xmat_wmax, set new positions to 0
        for (int j = w; j < new_w; j++)
            mat[i][j] = new_number(0);
    }
    return new_w;
}

void free_matrix(Number **mat, const int h) {
    for (int i = 0; i < h; i++)
        free(mat[0]);
    free(mat);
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


int get_x_coord(char *key, bool verbose) {
    char *contents = read_file("../inputs/day7.txt");
    int locations_len = 0;
    LocationDescriptionV2 **locations = get_locations_v3(contents, &locations_len, false);
    free(contents);

    // matrix for location equivalence equations
    int xmat_w = 2; // starting width: 2
    int xmat_h = 0; // starting height: 0

    // output col for x-coordinates, its length is xmat_h
    Number *xcol = malloc(0);

    // xmat is a pointer to a dynamically allocated list of pointers
    //   each of which point to a dynamically allocated list of integers
    //   each row: int *
    Number **xmat = malloc(0);
    // Number *    pointer to a Number

    // map [node key] -> column index;
    HashMap col_indices = new_hashmap();
    int num_cols = 0;
    char **col_names = malloc(0);

    for (int i = 0; i < locations_len; i++) {
        LocationDescriptionV2 *desc = locations[i];
        char *key = desc->key;
        switch (desc->type) {
            case (COORDS):
                {
                    Coordinates *coords = desc->val;
                    int col = get_column_index(
                            col_indices, (const char *)key, &num_cols, &col_names);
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
                    while (key_ind >= xmat_w || a_ind >= xmat_w || b_ind >= xmat_w)
                        xmat_w = expand_matrix(xmat, xmat_w, xmat_h);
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
    }

    xmat_w = num_cols;

    // for (int i = 0; i < xmat_h; i++) {
    //     printf("%d\n", xmat[i][0]);
    // }
    // printf("%d\n", xmat[542][0]);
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
    int target_row = 0;

    int xmat_display_w = 20;

    // bool verbose = false;

    if (verbose) printf("xmat dim: (%d, %d)\n", xmat_w, xmat_h);

    while (target_col < xmat_w && target_row < xmat_h) {

        // if (verbose) printf("\n====== Col %d =====\n", target_col);
        // if (verbose) printf("DEBUG 1000\n");

        int num_target_rows = 0;

        int *target_rows = get_target_rows(&num_target_rows, target_col, (const int **)xmat, xmat_h);
        // if (verbose) printf("DEBUG 1020\n");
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
        // if (verbose) printf("\nlead_row: %d\n", lead_row);
        if (lead_row == -1) {
            // if (verbose) printf("Failed to find lead_row, skipping target col %d\n", target_col);
            target_col++;
            continue;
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
                xmat[elim_row][j] = result;
            }

            // apply same operation on xcol
            {
                long result = (long) xcol[elim_row] * lead_coef - (long) xcol[lead_row] * elim_coef;
                assert(result >= INT_MIN && result <= INT_MAX);
                xcol[elim_row] = result;
            }

            // reduce_row(xmat[elim_row], xmat_w, &xcol[elim_row]);
            // xcol[elim
        }

        free(target_rows);

        // swap lead_row and target_row
        Number *tmp = xmat[target_row];
        xmat[target_row] = xmat[lead_row];
        xmat[lead_row] = tmp;

        // swap the same rows in xcol
        Number *t = malloc(sizeof(Number));
        *t = (Number){ .first_digit = xcol[target_row].first_digit, .neg = xcol[target_row].neg };
        xcol[target_row].first_digit = xcol[lead_row].first_digit;
        xcol[target_row].neg = xcol[lead_row].neg;
        xcol[lead_row].first_digit = t->first_digit;
        xcol[lead_row].neg = t->neg;
        free(t);

        target_col++;
        target_row++;
    }

    int col = get_column_index(
            col_indices, key, &num_cols, &col_names);
    printf("Not implemented (1)\n");
    return 1;
    // int row = -1;
    // for (int i = 0; i < xmat_h; i++) {
    //     if (xmat[i][col] != 0) {
    //         row = i;
    //         break;
    //     }
    // }


    // printnln(xcol[row]);
    // printnln(xmat[row][col]);
    // printf("x: %d\n", xcol[row] / xmat[row][col]);

    // printf("x: %d\n", xcol[row] / xmat[row][col]);

    /* free xcol */
    free(xcol);

    /* free xmat */
    free_matrix(xmat, xmat_h);

    /* free col_names */
    for (int i = 0; i < xmat_w; i++)
        free(col_names[i]);
    free(col_names);
    /***/

    /* free col_indices */
    free_hashmap(col_indices, free);

    /* free locations */
    for (int i = 0; i < locations_len; i++)
        free_location_description_v2(locations[i]);
    free(locations);

    return 0;
}

int main() {
    Number *nums = malloc(2 * sizeof(Number));
    nums[0] = new_number(1);
    nums[1] = new_number(1288388);
    char *s = fmtnum(nums[0]);
    printf("%s\n", s);
    free(s);

    s = fmtnum(nums[1]);
    printf("%s\n", s);
    free(s);

    // get_x_coord("SHOVEL", true);
    // get_y_coord("SHOVEL", false);
    // get_x_coord("X", false);
    // get_y_coord("X", false);
    return 0;
}
