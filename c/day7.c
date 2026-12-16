#include <stdio.h>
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

    for (int i = 0; i < h; i++) {
        printf("[ ");
        for (int j = 0; j < w; j++) {
            printf("%*d ", cell_widths[j], mat[i][j]);
        }
        printf("] = [ ");
        printf("%*d ", col_cell_width, col[i]);
        printf("]\n");
    }

    free(cell_widths);
}

int get_column_index(const HashMap col_indices, const char *key, int *max_col_index, char ***col_names) {
    printf("DEBUG 2000\n");
    int *col_index;
    if (!(col_index = (int*)hashmap_get(col_indices, key))) {
        printf("DEBUG 2100\n");
        col_index = malloc(sizeof(int));
        *col_index = (*max_col_index)++;
        hashmap_set(col_indices, key, col_index, free);
        *col_names = realloc(*col_names, *max_col_index * sizeof(char*));
        (*col_names)[*max_col_index - 1] = strdup(key);
    }
    printf("DEBUG 2100\n");
    return *col_index;
}

int *add_matrix_row(int ***mat, int **col, const int w, int *h) {
    printf("DEBUG 4000\n");
    int *new_row = calloc(0, w * sizeof(int));
    printf("DEBUG 4100\n");
    printf("*h: %d\n", *h);
    assert(mat);
    assert(*mat);
    printf("DEBUG 4110\n");
    assert(*mat = realloc(*mat, (*h + 1) * sizeof(int*)));
    printf("DEBUG 4200\n");
    assert(*col = realloc(*col, (*h + 1) * sizeof(int)));
    printf("DEBUG 4300\n");
    (*mat)[*h] = new_row;
    (*col)[*h] = 0;
    (*h)++;
    return new_row;
}

int main() {
    char *contents = read_file("../inputs/day7.txt");
    HashMap locations = get_locations(contents, false);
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
    int max_col_index = 0;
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
    HNode *node;
    // node->val
    // printf("node->val: %d\n", *(int*)node->val);
    // if (node) {
    //     printf("node is not NULL\n");
    // } else {
    //     printf("node is NULL\n");
    // }
    // while (node != NULL && strcmp(node->key, key) != 0) {
    //     printf("Next\n");
    //     node = node->next;
    // }

    // return 0;
    // assert(tmp);
    // printf("tmp: %d\n", *tmp);
    // if (!()) {
    /* add values to new row */
    // char *new_key = "A";
    // int *col_index;
    // if (!(col_index = (int*)hashmap_get(col_indices, new_key))) {
    //     col_index = malloc(sizeof(int));
    //     *col_index = ++max_col_index;
    //     hashmap_set(col_indices, new_key, col_index);
    // }
    /***/

    // /* compute cell widths for matrix printing */
    // int *cell_widths = calloc(xmat_w, sizeof(int));
    // for (int i = 0; i < xmat_h; i++) {
    //     for (int j = 0; j < xmat_w; j++) {
    //         int w = num_digits(xmat[i][j]);
    //         if (cell_widths[j] == 0 || w > cell_widths[j]) {
    //             cell_widths[j] = w;
    //         }
    //     }
    // }

    // /* print cell widths */
    // printf("cell_widths: [ ");
    // for (int j = 0; j < xmat_w; j++) {
    //     printf("%d ", cell_widths[j]);
    // }
    // printf("]\n");

    // /* compute xcol cell width for printing xcol */
    // int xcol_cell_width = 0;
    // for (int i = 0; i < xmat_h; i++) {
    //     int w = num_digits(xcol[i]);
    //     if (xcol_cell_width == 0 || w > xcol_cell_width) {
    //         xcol_cell_width = w;
    //     }
    // }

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


    // HNode *node;
    for (int i = 0; i < HASHMAP_SIZE; i++) {
        node = locations[i];
        if (!node) continue;
        while (node) {

            char *key = node->key;
            LocationDescription *desc = node->val;

            printf("[%s]: ", key);
            debug_location_info(desc);
            printf("\n");

            switch (desc->type) {
                case (COORDS):
                    Coordinates *coords = desc->val;

                    int *new_row = add_matrix_row(&xmat, &xcol, xmat_w, &xmat_h);
                    // int *new_row = calloc(0, xmat_w * sizeof(int));
                    // assert(xmat = realloc(xmat, (xmat_h + 1) * sizeof(int*)));
                    // assert(xcol = realloc(xcol, (xmat_h + 1) * sizeof(int)));
                    // xmat[xmat_h] = new_row;
                    // xcol[xmat_h] = coords->x;
                    // xmat_h++;
                    xcol[xmat_h - 1] = coords->x;

                    int col_index = get_column_index(
                            col_indices, (const char *)key, &max_col_index, &col_names);
                    // int *col_index;
                    // if (!(col_index = (int*)hashmap_get(col_indices, key))) {
                    //     col_index = malloc(sizeof(int));
                    //     *col_index = max_col_index++;
                    //     hashmap_set(col_indices, key, col_index, free);
                    //     col_names = realloc(col_names, max_col_index * sizeof(char*));
                    //     col_names[max_col_index - 1] = strdup(key);
                    // }
                    //
                    new_row[col_index] = 1;

                    break;

                case (INTERM):
                    Intermediate *interm = desc->val;

                    printf("DEBUG 3000\n");
                    {
                        assert(xmat);
                        printf("DEBUG 3010\n");
                        int *new_row = add_matrix_row(&xmat, &xcol, xmat_w, &xmat_h);
                        printf("DEBUG 3050\n");
                        // int *new_row = calloc(0, xmat_w * sizeof(int));
                        // assert(xmat = realloc(xmat, (xmat_h + 1) * sizeof(int*)));
                        // assert(xcol = realloc(xcol, (xmat_h + 1) * sizeof(int)));
                        // xmat[xmat_h] = new_row;
                        // xcol[xmat_h] = 0;
                        // xmat_h++;

                        int key_ind = get_column_index(
                                col_indices, (const char *)key, &max_col_index, &col_names);
                        int a_ind = get_column_index(
                                col_indices, (const char *)interm->a, &max_col_index, &col_names);
                        // int b_ind = get_column_index(col_indices, interm->b, &max_col_index, &col_names);
                        new_row[key_ind] = 2;
                        printf("DEBUG 3100\n");
                        new_row[a_ind] = -1;
                        printf("DEBUG 3200\n");
                        // new_row[b_ind] = -1;
                        // new_row

                        // int *col_index;
                        // if (!(col_index = (int*)hashmap_get(col_indices, key))) {
                        //     col_index = malloc(sizeof(int));
                        //     *col_index = max_col_index++;
                        //     hashmap_set(col_indices, key, col_index, free);
                        //     col_names = realloc(col_names, max_col_index * sizeof(char*));
                        //     col_names[max_col_index - 1] = strdup(key);
                        // }
                        // new_row[*col_index] = 2;

                    }
                    // printf("Not implemented: %s\n", get_location_desc_type(desc));
                    // exit(1);
                    break;

                default:
                    printf("Not implemented: %s\n", get_location_desc_type(desc));
                    exit(1);
            }

            printf("%d\n");
            print_matrix(xmat, xcol, xmat_w, xmat_h);
            // break;

            node = node->next;
        }
        break;
    }

    printf("DEBUG 1000\n");
    // printf("xcol[0]: %d\n", xcol[0]);
    print_matrix(xmat, xcol, xmat_w, xmat_h);

    for (int i = 0; i < max_col_index; i++)
        printf("%d: %s\n", i, col_names[i]);


    /* free col_names */
    for (int i = 0; i < max_col_index; i++)
        free(col_names[i]);
    free(col_names);
    /***/

    /* free col_indices */
    free_hashmap(col_indices, free);

    free_hashmap(locations, free_location_description);
}
