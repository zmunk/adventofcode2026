#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
// #include "lib/number-v1.c"

/*** day9_attempt1.c ***/
// #include "day9_attempt1.c"

const char **parse_raw_grid(char *inp, int *w, int *h) {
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

    return (const char**) grid;
}

void free_raw_grid(const char **grid, const int h) {
    for (int i = 0; i < h; i++)
        free((char **)grid[i]);
    free(grid);
}
/****************/

/*
Trace:
  - states:
      - resolved
      - unresolved
        - top_edge: (open/closed/null)
        - bottom_edge: ...
        - left_edge: ...
        - right_edge: ...

Methods on Trace:
- get_count_open()     - count of open edges
- get_count_closed()   - count of closed edges
- is_resolved()
- is_open(direction)
- _get_trace_in_direction()
- get_trace_above()
- get_trace_below()
- get_trace_on_left()
- get_trace_on_right()
- resolve_trace()      - returns true if successfully resolved, otherwise false
*/

typedef
enum EdgeState {
    UNKNOWN,
    CONNECTED,
    BLOCKED,
} EdgeState;

typedef
struct Edge {
    EdgeState state;
} Edge;

typedef
enum Direction { UP, DOWN, LEFT, RIGHT }
Direction;

typedef
struct Trace {
    Edge top_edge;
    Edge bottom_edge;
    Edge left_edge;
    Edge right_edge;
} Trace;

Trace *new_trace() {
    Trace *trace = malloc(sizeof(Trace));
    *trace = (Trace) {
        .top_edge    = (Edge){.state = UNKNOWN},
        .bottom_edge = (Edge){.state = UNKNOWN},
        .left_edge   = (Edge){.state = UNKNOWN},
        .right_edge  = (Edge){.state = UNKNOWN},
    };
    return trace;
}

// Trace *get_trace_above(Trace *trace, Grid *grid) {
//     // TODO
//
// }

typedef
enum TileType {
    OBSTRUCTION,
    TRACE,
} TileType;

typedef
struct Tile {
    TileType type;
    void *val; // -> NULL (obstruction) / Trace
} Tile;

// create_tile(char c);

typedef
struct Grid {
    int w;
    int h;
    Tile **tiles;
} Grid;


/* Grid methods
 *  parse_grid_v2()
 *  free_grid_v2()
 */

Grid *parse_grid_v2(const char **raw_grid, const int w, const int h) {
    Tile **tiles = malloc(h * sizeof(Tile*));
    for (int i = 0; i < h; i++) {
        tiles[i] = calloc(w, sizeof(Tile));
        for (int j = 0; j < w; j++) {
            char c = raw_grid[i][j];
            Tile *tile = &tiles[i][j];
            if (c == '#') {
                tile->type = OBSTRUCTION;
                continue;
            }
            tile->type = TRACE;
            tile->val = new_trace();
            Trace *trace = tile->val;

            if (c == 'J' || c == 'L')
                trace->top_edge.state = CONNECTED;
            if (c == 'F' || c == '7')
                trace->bottom_edge.state = CONNECTED;
            if (c == 'J' || c == '7')
                trace->left_edge.state = CONNECTED;
            if (c == 'F' || c == 'L')
                trace->right_edge.state = CONNECTED;

        }
    }

    Grid *grid = malloc(sizeof(Grid));
    *grid = (Grid){.w=w, .h=h, .tiles=tiles};
    return grid;
}

void free_tiles(Tile **tiles, const int h) {
    for (int i = 0; i < h; i++)
        free(tiles[i]);
    free(tiles);
}

void free_grid_v2(Grid *grid) {
    free_tiles(grid->tiles, grid->h);
    free(grid);
}

Trace *get_trace(Grid *grid, int row, int col) {
    if (!(row >= 0 && row < grid->h) || !(col >= 0 && col < grid->w)) return NULL;
    Tile *tile = &grid->tiles[row][col];
    assert(tile);
    if(tile->type != TRACE) return NULL;
    Trace *trace = tile->val;
    return trace;
}

typedef
struct Coords {
    int row;
    int col;
} Coords;

Coords coords_above(Coords coords) { return (Coords){coords.row - 1, coords.col}; }
Coords coords_below(Coords coords) { return (Coords){coords.row + 1, coords.col}; }
Coords coords_on_left(Coords coords) { return (Coords){coords.row, coords.col - 1}; }
Coords coords_on_right(Coords coords) { return (Coords){coords.row, coords.col + 1}; }

// if anything was modified, return 1, otherwise return 0
int update_trace_edge(Grid *grid, Coords coords, Direction dir, EdgeState state) {
    Trace *trace = get_trace(grid, coords.row, coords.col);
    if (!trace) return 0;
    Edge *edge;
    switch (dir) {
        case UP:
            edge = &trace->top_edge;
            break;
        case DOWN:
            edge = &trace->bottom_edge;
            break;
        case LEFT:
            edge = &trace->left_edge;
            break;
        case RIGHT:
            edge = &trace->right_edge;
            break;
    }
    if (edge->state == state) return 0;
    edge->state = state;
    return 1;
}

char *get_trace_shape(Trace *trace) {
    if (trace->top_edge.state == CONNECTED && trace->bottom_edge.state == CONNECTED)
        return "│";
    if (trace->top_edge.state == CONNECTED && trace->left_edge.state == CONNECTED)
        return "┘";
    if (trace->top_edge.state == CONNECTED && trace->right_edge.state == CONNECTED)
        return "└";
    if (trace->left_edge.state == CONNECTED && trace->right_edge.state == CONNECTED)
        return "─";
    if (trace->left_edge.state == CONNECTED && trace->bottom_edge.state == CONNECTED)
        return "┐";
    if (trace->right_edge.state == CONNECTED && trace->bottom_edge.state == CONNECTED)
        return "┌";
    return " ";
}

void print_trace(Trace *trace, int verbose) {
    if (trace->top_edge.state == CONNECTED && trace->bottom_edge.state == CONNECTED) {
        printf("│");
        return;
    }
    if (trace->top_edge.state == CONNECTED && trace->left_edge.state == CONNECTED) {
        printf("┘");
        return;
    }
    if (trace->top_edge.state == CONNECTED && trace->right_edge.state == CONNECTED) {
        printf("└");
        return;
    }
    if (trace->left_edge.state == CONNECTED && trace->right_edge.state == CONNECTED) {
        printf("─");
        return;
    }
    if (trace->left_edge.state == CONNECTED && trace->bottom_edge.state == CONNECTED) {
        printf("┐");
        return;
    }
    if (trace->right_edge.state == CONNECTED && trace->bottom_edge.state == CONNECTED) {
        printf("┌");
        return;
    }
    int num_connected = 0;
    if (trace->top_edge.state == CONNECTED)
        num_connected++;
    if (trace->bottom_edge.state == CONNECTED)
        num_connected++;
    if (trace->left_edge.state == CONNECTED)
        num_connected++;
    if (trace->right_edge.state == CONNECTED)
        num_connected++;
    // if (num_connected == 0) {
    //     printf(" ");
    //     return;
    // }
    if (verbose == 0) {
        printf(" ");
        return;
    }
    // printf(" ");
    // printf("%d", num_connected);
    int num_blocked = 0;
    if (trace->top_edge.state == BLOCKED)    num_blocked++;
    if (trace->bottom_edge.state == BLOCKED) num_blocked++;
    if (trace->left_edge.state == BLOCKED)   num_blocked++;
    if (trace->right_edge.state == BLOCKED)  num_blocked++;

    int num_possibilities;
    if (num_connected == 0) {
        assert(num_blocked != 2);
        if (num_blocked == 1) {
            num_possibilities = 3;
        } else {
            assert(num_blocked == 0);
            num_possibilities = 6;
        }
        // assert(num_blocked == 
    } else {
        assert(num_connected == 1); // this might be incorrect
        assert(num_blocked != 2);
        if (num_blocked == 1) {
            num_possibilities = 2;
        } else {
            assert(num_blocked == 0);
            num_possibilities = 3;
        }
    }
    printf("%d", num_possibilities);
    return;
}

void print_grid(const Grid *grid, int verbose) {
    for (int i = 0; i < grid->h; i++) {
        for (int j = 0; j < grid->w; j++) {
            Tile *tile = &grid->tiles[i][j];
            switch (tile->type) {
                case OBSTRUCTION:
                    printf("#");
                    break;
                case TRACE:
                    {
                        print_trace(tile->val, verbose);
                        // Trace *trace = tile->val;
                        //
                        //
                        //
                        // printf("%s", get_trace_shape(trace));
                    }
                    break;
            }
        }
        printf("\n");
    }
}

// for each trace, ensure all connected edges are reciprocated by the neighboring
// trace that shares that edge
//
// if modified return 1, else 0
int propagate_connections(Grid *grid) {
    bool modified = false;
    for (int i = 0; i < grid->h; i++) {
        for (int j = 0; j < grid->w; j++) {
            Coords coords = {i, j};
            Trace *trace = get_trace(grid, i, j);
            if (!trace) continue;

            if (trace->top_edge.state == CONNECTED) {
                int res = update_trace_edge(grid, coords_above(coords),    DOWN, CONNECTED);
                if (res > 0) modified = true;
            }
            if (trace->bottom_edge.state == CONNECTED) {
                int res = update_trace_edge(grid, coords_below(coords),    UP, CONNECTED);
                if (res > 0) modified = true;
            }
            if (trace->right_edge.state == CONNECTED) {
                int res = update_trace_edge(grid, coords_on_right(coords), LEFT, CONNECTED);
                if (res > 0) modified = true;
            }
            if (trace->left_edge.state == CONNECTED) {
                int res = update_trace_edge(grid, coords_on_left(coords),  RIGHT, CONNECTED);
                if (res > 0) modified = true;
            }

        }
    }
    if (modified) return 1;
    return 0;
}

// for each trace, if 2 edges are connected, ensure the other two are blocked
//
// if modified return 1, else 0
int sync_trace_blocked_edges(Grid *grid) {
    bool modified = false;
    for (int i = 0; i < grid->h; i++) {
        for (int j = 0; j < grid->w; j++) {
            Coords coords = {i, j};
            Trace *trace = get_trace(grid, i, j);
            if (!trace) continue;
            int res;
            if (trace->top_edge.state == CONNECTED && trace->bottom_edge.state == CONNECTED) {
                res = update_trace_edge(grid, coords_on_left(coords),  RIGHT, BLOCKED); // left
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords_on_right(coords), LEFT, BLOCKED); // right
                if (res > 0) modified = true;
            }
            if (trace->top_edge.state == CONNECTED && trace->left_edge.state == CONNECTED) {
                res = update_trace_edge(grid, coords_on_right(coords), LEFT, BLOCKED); // right
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords_below(coords), UP, BLOCKED); // bottom
                if (res > 0) modified = true;
            }
            if (trace->top_edge.state == CONNECTED && trace->right_edge.state == CONNECTED) {
                res = update_trace_edge(grid, coords_on_left(coords), RIGHT, BLOCKED); // left
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords_below(coords), UP, BLOCKED); // bottom
                if (res > 0) modified = true;
            }
            if (trace->left_edge.state == CONNECTED && trace->right_edge.state == CONNECTED) {
                res = update_trace_edge(grid, coords_above(coords), DOWN, BLOCKED); // top
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords_below(coords), UP, BLOCKED); // bottom
                if (res > 0) modified = true;
            }
            if (trace->left_edge.state == CONNECTED && trace->bottom_edge.state == CONNECTED) {
                res = update_trace_edge(grid, coords_above(coords), DOWN, BLOCKED); // top
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords_on_right(coords), LEFT, BLOCKED); // right
                if (res > 0) modified = true;
            }
            if (trace->right_edge.state == CONNECTED && trace->bottom_edge.state == CONNECTED) {
                res = update_trace_edge(grid, coords_on_left(coords), RIGHT, BLOCKED); // left
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords_above(coords), DOWN, BLOCKED); // top
                if (res > 0) modified = true;
            }
        }
    }
    if (modified) return 1;
    return 0;
}

// for each trace, if 2 edges are blocked, ensure the other two are connected
//
// if modified return 1, else 0
int sync_trace_connected_edges(Grid *grid) {
    bool modified = false;
    for (int i = 0; i < grid->h; i++) {
        for (int j = 0; j < grid->w; j++) {
            Coords coords = {i, j};
            Trace *trace = get_trace(grid, i, j);
            if (!trace) continue;
            int res;
            if (trace->top_edge.state == BLOCKED && trace->bottom_edge.state == BLOCKED) {
                res = update_trace_edge(grid, coords, RIGHT, CONNECTED);
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords, LEFT, CONNECTED);
                if (res > 0) modified = true;
            }
            if (trace->top_edge.state == BLOCKED && trace->left_edge.state == BLOCKED) {
                res = update_trace_edge(grid, coords, RIGHT, CONNECTED);
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords, DOWN, CONNECTED);
                if (res > 0) modified = true;
            }
            if (trace->top_edge.state == BLOCKED && trace->right_edge.state == BLOCKED) {
                res = update_trace_edge(grid, coords, DOWN, CONNECTED);
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords, LEFT, CONNECTED);
                if (res > 0) modified = true;
            }
            if (trace->left_edge.state == BLOCKED && trace->right_edge.state == BLOCKED) {
                res = update_trace_edge(grid, coords, UP, CONNECTED);
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords, DOWN, CONNECTED);
                if (res > 0) modified = true;
            }
            if (trace->left_edge.state == BLOCKED && trace->bottom_edge.state == BLOCKED) {
                res = update_trace_edge(grid, coords, RIGHT, CONNECTED);
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords, UP, CONNECTED);
                if (res > 0) modified = true;
            }
            if (trace->right_edge.state == BLOCKED && trace->bottom_edge.state == BLOCKED) {
                res = update_trace_edge(grid, (Coords){i, j}, UP, CONNECTED);
                if (res > 0) modified = true;
                res = update_trace_edge(grid, (Coords){i, j}, LEFT, CONNECTED);
                if (res > 0) modified = true;
            }
        }
    }
    if (modified) return 1;
    return 0;
}

int main() {
    char *sample2 =
        "...#..\n"
        "......\n"
        "F...F.\n"
        "L..7..\n"
        "......\n"
        "...#..\n";

    int w, h;
    const char **raw_grid = parse_raw_grid(sample2, &w, &h);
    Grid *grid = parse_grid_v2(raw_grid, w, h);
    free_raw_grid(raw_grid, h);

    print_grid(grid, 0);
    printf("-----------------------\n");

    /* run this only at the beginning */
    for (int i = 0; i < grid->h; i++) {
        for (int j = 0; j < grid->w; j++) {
            Coords coords = {i, j};

            if (grid->tiles[i][j].type == OBSTRUCTION) {
                update_trace_edge(grid, coords_above(coords), DOWN, BLOCKED);
                update_trace_edge(grid, coords_below(coords), UP, BLOCKED);
                update_trace_edge(grid, coords_on_left(coords), RIGHT, BLOCKED);
                update_trace_edge(grid, coords_on_right(coords), LEFT, BLOCKED);
                continue;
            }

            Trace *trace = get_trace(grid, i, j);
            if (!trace) continue;
            if (i != 0 && i != grid->h-1 && j != 0 && j != grid->w-1) continue; 
            if (i == 0)         update_trace_edge(grid, coords, UP, BLOCKED);
            if (i == grid->h-1) update_trace_edge(grid, coords, DOWN, BLOCKED);
            if (j == 0)         update_trace_edge(grid, coords, LEFT, BLOCKED);
            if (j == grid->w-1) update_trace_edge(grid, coords, RIGHT, BLOCKED);
        }
    }

    int res;
    bool modified = true;
    while (modified) {
        modified = false;
        res = propagate_connections(grid);
        if (res > 0) modified = true;
        res = sync_trace_blocked_edges(grid);
        if (res > 0) modified = true;
        res = sync_trace_connected_edges(grid);
        if (res > 0) modified = true;

        print_grid(grid, 0);
        printf("-----------------------\n");
    }

    print_grid(grid, 1);

    // TODO:
    //   - copy grid
    //   - find unresolved trace that has 2 possibilities
    //   - assume first possibility
    //   - under assumption, see if it leads to immediate contradiction or loop that doesn't traverse the whole grid
    //     - if failure, rule out assumption in original grid

    free_grid_v2(grid);

    // for (int i = 0; i < h; i++)
    //     free(grid[i]);
    // free(grid);

    // char *sample2 =
    //     "...#..\n"
    //     "......\n"
    //     "F...F.\n"
    //     "L..7..\n"
    //     "......\n"
    //     "...#..\n";
    //
    // char *sample3 = 
    //     "..........\n"
    //     ".|.F..|...\n"
    //     "..|....-..\n"
    //     "...L.F-..J\n"
    //     "L...#...-.\n"
    //     ".....-...|\n"
    //     "..7#L..|..\n"
    //     "|.........\n"
    //     "..||..-.-.\n"
    //     "..........\n";
    //
    // grid = parse_grid(sample3, &w, &h);
    // print_grid(grid, w, h);
    //
    // int modified = true;
    // while (modified) {
    //     modified = find_traces(grid, w, h);
    //     printf("modified: %d\n", modified);
    //     printf("----\n");
    //     print_grid(grid, w, h);
    // }
    //
    // // printf("Print time: %ld\n", get_print_time(grid, w, h));
    //
    // // free grid
    // for (int i = 0; i < h; i++)
    //     free(grid[i]);
    // free(grid);
    //
    // char *contents = (char*)malloc(1);
    // contents = read_file("../inputs/day9.txt", contents);
    //
    // grid = parse_grid(contents, &w, &h);
    //
    // free(contents);
    //
    // // print_grid(grid, w, h);
    //
    // int num_steps = 0;
    // modified = true;
    // while (modified) {
    //     modified = find_traces(grid, w, h);
    //     num_steps++;
    //     // printf("modified: %d\n", modified);
    //     // printf("----\n");
    //     // print_grid(grid, w, h);
    // }
    //
    // p = get_print_time(grid, w, h);
    // printnln(p);
    // // assert(strcmp(fmtnum(p), "50104") == 0);
    // free_number(p);
    // // printf("Print time: %d\n", get_print_time(grid, w, h));
    // printf("num_steps: %d\n", num_steps);
    // // printf("(%d, %d)\n", w, h);
    //
    //
    // // free grid
    // for (int i = 0; i < h; i++)
    //     free(grid[i]);
    // free(grid);

}
