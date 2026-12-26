#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include "lib/hash-v2.c"
#include "lib/read-v1.c"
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

char *fmt_direction(Direction d, char *buf) {
    switch (d) {
        case UP:
            strcpy(buf, "up");
            break;
        case DOWN:
            strcpy(buf, "down");
            break;
        case LEFT:
            strcpy(buf, "left");
            break;
        case RIGHT:
            strcpy(buf, "right");
            break;
    }
    return buf;
}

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

void fmt_trace(char *buf, Trace *trace) {
    if (trace->top_edge.state == CONNECTED && trace->bottom_edge.state == CONNECTED) {
        strcpy(buf, "│");
        return;
    }
    if (trace->top_edge.state == CONNECTED && trace->left_edge.state == CONNECTED) {
        strcpy(buf, "┘");
        return;
    }
    if (trace->top_edge.state == CONNECTED && trace->right_edge.state == CONNECTED) {
        strcpy(buf, "└");
        return;
    }
    if (trace->left_edge.state == CONNECTED && trace->right_edge.state == CONNECTED) {
        strcpy(buf, "─");
        return;
    }
    if (trace->left_edge.state == CONNECTED && trace->bottom_edge.state == CONNECTED) {
        strcpy(buf, "┐");
        return;
    }
    if (trace->right_edge.state == CONNECTED && trace->bottom_edge.state == CONNECTED) {
        strcpy(buf, "┌");
        return;
    }
    strcpy(buf, " ");
}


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
 *  new_grid()
 *  free_grid()
 */

Grid *new_grid(const char **raw_grid, const int w, const int h) {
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

Grid *copy_grid(const Grid *grid) {
    Tile **tiles = malloc(grid->h * sizeof(Tile*));
    for (int i = 0; i < grid->h; i++) {
        tiles[i] = calloc(grid->w, sizeof(Tile));
        for (int j = 0; j < grid->w; j++) {
            Tile *tile = &grid->tiles[i][j];
            Trace *trace = tile->val;

            Tile *new_tile = &tiles[i][j];
            new_tile->type = tile->type;

            if (new_tile->type == OBSTRUCTION)
                continue;

            new_tile->val = new_trace();

            Trace *new_trace = new_tile->val;
            new_trace->top_edge.state = trace->top_edge.state;
            new_trace->bottom_edge.state = trace->bottom_edge.state;
            new_trace->left_edge.state = trace->left_edge.state;
            new_trace->right_edge.state = trace->right_edge.state;
        }
    }

    Grid *new_grid = malloc(sizeof(Grid));
    *new_grid = (Grid){.w=grid->w, .h=grid->h, .tiles=tiles};
    return new_grid;
}

void free_tiles(Tile **tiles, const int h) {
    for (int i = 0; i < h; i++)
        free(tiles[i]);
    free(tiles);
}

void free_grid(Grid *grid) {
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

Coords coords_in_direction(Coords coords, Direction dir) {
    switch (dir) {
        case UP:
            return (Coords){coords.row - 1, coords.col};
        case DOWN:
            return (Coords){coords.row + 1, coords.col};
        case LEFT:
            return (Coords){coords.row, coords.col - 1};
        case RIGHT:
            return (Coords){coords.row, coords.col + 1};
    }
}

Coords *new_coords_in_direction(Coords coords, Direction dir) {
    Coords *new_coords = malloc(sizeof(Coords));
    switch (dir) {
        case UP:
            *new_coords = (Coords){coords.row - 1, coords.col};
            break;
        case DOWN:
            *new_coords = (Coords){coords.row + 1, coords.col};
            break;
        case LEFT:
            *new_coords = (Coords){coords.row, coords.col - 1};
            break;
        case RIGHT:
            *new_coords = (Coords){coords.row, coords.col + 1};
            break;
    }
    return new_coords;
}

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

int get_num_possibilities(Trace *trace) {
    int num_connected = 0, num_blocked = 0;

    if (trace->top_edge.state == CONNECTED)    num_connected++;
    if (trace->bottom_edge.state == CONNECTED) num_connected++;
    if (trace->left_edge.state == CONNECTED)   num_connected++;
    if (trace->right_edge.state == CONNECTED)  num_connected++;

    if (trace->top_edge.state == BLOCKED)    num_blocked++;
    if (trace->bottom_edge.state == BLOCKED) num_blocked++;
    if (trace->left_edge.state == BLOCKED)   num_blocked++;
    if (trace->right_edge.state == BLOCKED)  num_blocked++;

    // printf("num_connected: %d", num_connected);
    // printf(", num_blocked: %d\n", num_blocked);

    if (num_connected == 2) {
        assert(num_blocked == 2);
        return 1;
    }

    int num_possibilities;
    if (num_connected == 0) {
        assert(num_blocked != 2);
        if (num_blocked == 1) {
            num_possibilities = 3;
        } else {
            assert(num_blocked == 0);
            num_possibilities = 6;
        }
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
    return num_possibilities;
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
    if (verbose == 0) {
        printf(" ");
        return;
    }
    printf("%d", get_num_possibilities(trace));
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
                    print_trace(tile->val, verbose);
                    break;
            }
        }
        printf("\n");
    }
}


// for each trace, ensure all connected edges are reciprocated by the neighboring
// trace that shares that edge
//
// TODO: likewise for blocked edges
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

            if (trace->top_edge.state == BLOCKED) {
                int res = update_trace_edge(grid, coords_above(coords),    DOWN, BLOCKED);
                if (res > 0) modified = true;
            }
            if (trace->bottom_edge.state == BLOCKED) {
                int res = update_trace_edge(grid, coords_below(coords),    UP, BLOCKED);
                if (res > 0) modified = true;
            }
            if (trace->right_edge.state == BLOCKED) {
                int res = update_trace_edge(grid, coords_on_right(coords), LEFT, BLOCKED);
                if (res > 0) modified = true;
            }
            if (trace->left_edge.state == BLOCKED) {
                int res = update_trace_edge(grid, coords_on_left(coords),  RIGHT, BLOCKED);
                if (res > 0) modified = true;
            }

        }
    }
    if (modified) return 1;
    return 0;
}

// TODO: fix
// TODO: combine with sync_trace_connected_edges into one function: sync_trace_edges()
// for each trace, if 2 edges are connected, ensure the other two are blocked
// and vice versa
//
// if modified return 1, else 0
int sync_trace_edges(Grid *grid) {
    bool modified = false;
    for (int i = 0; i < grid->h; i++) {
        for (int j = 0; j < grid->w; j++) {
            Coords coords = {i, j};
            Trace *trace = get_trace(grid, i, j);
            if (!trace) continue;
            int res;
            if (trace->top_edge.state == CONNECTED && trace->bottom_edge.state == CONNECTED) {
                // res = update_trace_edge(grid, coords_on_left(coords),  RIGHT, BLOCKED); // left
                // if (res > 0) modified = true;
                // res = update_trace_edge(grid, coords_on_right(coords), LEFT, BLOCKED); // right
                // if (res > 0) modified = true;
                res = update_trace_edge(grid, coords, LEFT, BLOCKED);
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords, RIGHT, BLOCKED);
                if (res > 0) modified = true;
            }
            if (trace->top_edge.state == CONNECTED && trace->left_edge.state == CONNECTED) {
                res = update_trace_edge(grid, coords, DOWN, BLOCKED);
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords, RIGHT, BLOCKED);
                if (res > 0) modified = true;
                // res = update_trace_edge(grid, coords_on_right(coords), LEFT, BLOCKED); // right
                // if (res > 0) modified = true;
                // res = update_trace_edge(grid, coords_below(coords), UP, BLOCKED); // bottom
                // if (res > 0) modified = true;
            }
            if (trace->top_edge.state == CONNECTED && trace->right_edge.state == CONNECTED) {
                // res = update_trace_edge(grid, coords_on_left(coords), RIGHT, BLOCKED); // left
                // if (res > 0) modified = true;
                // res = update_trace_edge(grid, coords_below(coords), UP, BLOCKED); // bottom
                // if (res > 0) modified = true;
                res = update_trace_edge(grid, coords, DOWN, BLOCKED);
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords, LEFT, BLOCKED);
                if (res > 0) modified = true;
            }
            if (trace->left_edge.state == CONNECTED && trace->right_edge.state == CONNECTED) {
                // res = update_trace_edge(grid, coords_above(coords), DOWN, BLOCKED); // top
                // if (res > 0) modified = true;
                // res = update_trace_edge(grid, coords_below(coords), UP, BLOCKED); // bottom
                // if (res > 0) modified = true;
                res = update_trace_edge(grid, coords, UP, BLOCKED);
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords, DOWN, BLOCKED);
                if (res > 0) modified = true;
            }
            if (trace->left_edge.state == CONNECTED && trace->bottom_edge.state == CONNECTED) {
                res = update_trace_edge(grid, coords, UP, BLOCKED);
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords, RIGHT, BLOCKED);
                if (res > 0) modified = true;
                // res = update_trace_edge(grid, coords_above(coords), DOWN, BLOCKED); // top
                // if (res > 0) modified = true;
                // res = update_trace_edge(grid, coords_on_right(coords), LEFT, BLOCKED); // right
                // if (res > 0) modified = true;
            }
            if (trace->right_edge.state == CONNECTED && trace->bottom_edge.state == CONNECTED) {
                // res = update_trace_edge(grid, coords_on_left(coords), RIGHT, BLOCKED); // left
                // if (res > 0) modified = true;
                // res = update_trace_edge(grid, coords_above(coords), DOWN, BLOCKED); // top
                // if (res > 0) modified = true;
                res = update_trace_edge(grid, coords, LEFT, BLOCKED);
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords, UP, BLOCKED);
                if (res > 0) modified = true;
            }

            if (trace->top_edge.state == BLOCKED && trace->bottom_edge.state == BLOCKED) {
                res = update_trace_edge(grid, coords, LEFT, CONNECTED);
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords, RIGHT, CONNECTED);
                if (res > 0) modified = true;
            }
            if (trace->top_edge.state == BLOCKED && trace->left_edge.state == BLOCKED) {
                res = update_trace_edge(grid, coords, DOWN, CONNECTED);
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords, RIGHT, CONNECTED);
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
                res = update_trace_edge(grid, coords, UP, CONNECTED);
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords, RIGHT, CONNECTED);
                if (res > 0) modified = true;
            }
            if (trace->right_edge.state == BLOCKED && trace->bottom_edge.state == BLOCKED) {
                res = update_trace_edge(grid, coords, LEFT, CONNECTED);
                if (res > 0) modified = true;
                res = update_trace_edge(grid, coords, UP, CONNECTED);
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

typedef HashMap HashSet;

/*** HashSet ***/

/* Interface */

HashSet new_hashset();
// HashSet *new_hashset_ref();
void hashset_add(HashSet set, Coords coords);
bool hashset_contains(HashSet set, Coords coords);
void free_hashset(HashSet set);

/* Implementation */

HashMap new_hashset() {
    return new_hashmap();
}

// HashMapLinkedListNode ***new_hashset_ref() {
//     return new_hashmap();
// }

void free_dummy(void *ptr) {}

char *create_hashset_key(Coords coords, char *key) {
    sprintf(key, "%d,%d", coords.row, coords.col);
    return key;

}
void hashset_add(HashMap map, Coords coords) {
    static int flag = 1;
    char key[8];
    hashmap_set(map, create_hashset_key(coords, key), (void*)&flag, free_dummy);
}

void hashset_add_verbose(HashMap map, Coords coords) {
    static int flag = 1;
    char key[8];
    hashmap_set(map, create_hashset_key(coords, key), (void*)&flag, free_dummy);
    printf("[%s]\n", key);
}

bool hashset_contains(HashMap map, Coords coords) {
    char key[8];
    void *p = hashmap_get(map, create_hashset_key(coords, key));
    return p != NULL;
}

void free_hashset(HashMap map) {
    free_hashmap(map, free_dummy);
}

/********************/

void debug_hashmap(HashMap map) {
    for (int i = 0; i < HASHMAP_SIZE; i++) {
        HNode *node = map[i];
        while (node) {
            HNode *next = node->next;
            // printf("[%s]: %d\n", node->key, *(int *)node->val);
            // free(node->key);
            // free_val(node->val);
            // free(node);
            node = next;
        }
    }
}

Direction *get_direction_with_edge_state(Trace *trace, EdgeState state) {
    Direction *res, d;

    if      (trace->top_edge.state    == state) d = UP;
    else if (trace->bottom_edge.state == state) d = DOWN;
    else if (trace->left_edge.state   == state) d = LEFT;
    else if (trace->right_edge.state  == state) d = RIGHT;
    else return NULL;

    res = malloc(sizeof(Direction));
    *res = d;

    return res;
}

// status 0: found direction
// status 1: direction leads to start
// status 2: direction in ignore set
int get_move_direction_impl(Direction **out, Direction d, Coords coords, HashSet ignore, Coords start) {
    if (*out != NULL) return 0;
    Coords next_pos = coords_in_direction(coords, d);
    if (next_pos.row == start.row && next_pos.col == start.col) return 1;
    if (hashset_contains(ignore, next_pos)) return 2;
    *out = malloc(sizeof(Direction));
    **out = d;
    return 0;
    // Direction *res = malloc(sizeof(Direction));
    // *res = d;
    // return res;

    // if 
    // if (
// Direction *get_move_direction_impl(Direction d, Coords coords, HashSet ignore, Coords start) {

        // return NULL;
}

Direction *follow_trace(Trace *trace, Coords *coords, Direction *last_move) {
// Coords *follow_trace(Trace *trace, Coords *coords, Direction *last_move) {
    Direction *res = NULL;
    if ((last_move == NULL || *last_move != DOWN) && trace->top_edge.state == CONNECTED)
    {
        res = malloc(sizeof(Direction));
        *res = UP;
    }
        // return new_coords_in_direction(coords, UP);
    if ((last_move == NULL || *last_move != UP) && trace->bottom_edge.state == CONNECTED)
    {
        res = malloc(sizeof(Direction));
        *res = DOWN;
    }
        // return new_coords_in_direction(coords, DOWN);
    if ((last_move == NULL || *last_move != RIGHT) && trace->left_edge.state == CONNECTED)
    {
        res = malloc(sizeof(Direction));
        *res = LEFT;
    }
        // return new_coords_in_direction(coords, LEFT);
    if ((last_move == NULL || *last_move != LEFT) && trace->right_edge.state == CONNECTED)
    {
        res = malloc(sizeof(Direction));
        *res = RIGHT;
    }
    return res;
        // return new_coords_in_direction(coords, RIGHT);
    // return NULL;
}

// find a connected edge whose coordinates are not in the ignore set
// status 0: found direction
// status 1: start is only valid direction, direction returns NULL
// status 2: no directions found, direction returns NULL
int get_move_direction(Direction **out, Trace *trace, Coords *coords, HashSet ignore, Coords *start
// int get_move_direction(Direction **out, Trace *trace, Coords *coords, HashSet ignore, Coords *start
// Direction *get_move_direction(Trace *trace, Coords *coords, HashSet ignore, Coords *start
        // int *status
        ) {
    // Direction *d_ptr = NULL;

    // int status = 0;

    int status = 0;
    if (trace->top_edge.state == CONNECTED) {
        int res = get_move_direction_impl(out, UP, *coords, ignore, *start);
        if (res == 0) return 0;
        if (res == 1) status = 1;
        // if (!hashset_contains(ignore, coords_in_direction(*coords, UP))) {
        //     d_ptr = malloc(sizeof(Direction));
        //     *d_ptr = UP;
        // }
    }
    if (trace->bottom_edge.state == CONNECTED) {
    // if (!d_ptr && trace->bottom_edge.state == CONNECTED) {
        int res = get_move_direction_impl(out, DOWN, *coords, ignore, *start);
        if (res == 0) return 0;
        if (res == 1) status = 1;
        // if (!hashset_contains(ignore, coords_in_direction(*coords, DOWN))) {
        //     d_ptr = malloc(sizeof(Direction));
        //     *d_ptr = DOWN;
        // }
    }
    if (trace->left_edge.state   == CONNECTED) {
        int res = get_move_direction_impl(out, LEFT, *coords, ignore, *start);
        if (res == 0) return 0;
        if (res == 1) status = 1;

        // if (!hashset_contains(ignore, coords_in_direction(*coords, LEFT))) {
        //     d_ptr = malloc(sizeof(Direction));
        //     *d_ptr = LEFT;
        // }
    }
    if (trace->right_edge.state  == CONNECTED) {
        int res = get_move_direction_impl(out, RIGHT, *coords, ignore, *start);
        if (res == 0) return 0;
        if (res == 1) status = 1;
        // if (!hashset_contains(ignore, coords_in_direction(*coords, RIGHT))) {
        //     d_ptr = malloc(sizeof(Direction));
        //     *d_ptr = RIGHT;
        // }
    }

    if (status == 1) return 1;
    else             return 2;

    // if (!d_ptr) return NULL;
}

void fmt_grid(const Grid *grid, void *highlights, char **out) {
    static char *grey =   "\e[90m";
    static char *yellow = "\e[93m";
    static char *reset =  "\e[0m";

    char hl_key[8];
    char *buf = malloc(10);

    for (int i = 0; i < grid->h; i++) {
        for (int j = 0; j < grid->w; j++) {
            Tile *tile = &grid->tiles[i][j];
            switch (tile->type) {
                case OBSTRUCTION:
                    *out += sprintf(*out, "%s" "#" "%s", grey, reset);
                    // printf("%s" "#" "%s", grey, reset);
                    break;
                case TRACE:
                    fmt_trace(buf, tile->val);
                    if (!highlights)  {
                        *out += sprintf(*out, "%s", buf);
                        // printf("%s", buf);
                        break;
                    }
                    char *color = hashmap_get(highlights, create_hashset_key((Coords){i, j}, hl_key));
                    if (!color) {
                        *out += sprintf(*out, "%s", buf);
                        // printf("%s", buf);
                        break;
                    }
                    *out += sprintf(*out, "%s" "%s" "%s", color, buf, reset);
                    // printf("%s" "%s" "%s", color, buf, reset);
            }
        }
        *out += sprintf(*out, "\n");
        // printf("\n");
    }
    free(buf);
}

void print_grid_v3(const Grid *grid, int verbose, void *highlights) {
    static char *grey =   "\e[90m";
    static char *yellow = "\e[93m";
    static char *reset =  "\e[0m";

    static int screen_height = 30;

    int h = grid->h;
    if (h > screen_height)
        h = screen_height;

    char hl_key[8];
    char *buf = malloc(10);

    for (int i = 0; i < h; i++) {
        for (int j = 0; j < grid->w; j++) {
            Tile *tile = &grid->tiles[i][j];
            switch (tile->type) {
                case OBSTRUCTION:
                    printf("%s" "#" "%s", grey, reset);
                    break;
                case TRACE:
                    fmt_trace(buf, tile->val);
                    if (!highlights) {
                        printf("%s", buf);
                        break;
                    }
                    char *color = hashmap_get(highlights, create_hashset_key((Coords){i, j}, hl_key));
                    if (!color) {
                        printf("%s", buf);
                        break;
                    }
                    printf("%s" "%s" "%s", color, buf, reset);
            }
        }
        printf("\n");
    }
    free(buf);
}

void print_grid_v2(const Grid *grid, int verbose, HashMap highlights) {
    static char *grey =   "\e[90m";
    static char *yellow = "\e[93m";
    static char *reset =  "\e[0m";

    for (int i = 0; i < grid->h; i++) {
        for (int j = 0; j < grid->w; j++) {
            Tile *tile = &grid->tiles[i][j];
            switch (tile->type) {
                case OBSTRUCTION:
                    printf("%s" "#" "%s", grey, reset);
                    break;
                case TRACE:
                    {
                        char key[8];
                        char *color = hashmap_get(highlights, create_hashset_key((Coords){i, j}, key));
                        char *buf = malloc(10);
                        fmt_trace(buf, tile->val);
                        if (color) {
                            printf("%s" "%s" "%s", color, buf, reset);
                        } else {
                            printf("%s", buf);
                        }
                        free(buf);
                        break;
                    }
            }
        }
        printf("\n");
    }
}

// set loop if found, otherwise leave it as is
void search_for_loops(Grid *grid, HashSet *loop) {
    HashSet processed = new_hashset();
    HashSet path = NULL;
    for (int i = 0; i < grid->h; i++) {
        for (int j = 0; j < grid->w; j++) {
            Trace *t = get_trace(grid, i, j);
            if (!t) continue;
            Coords *start_coords = malloc(sizeof(Coords));
            *start_coords = (Coords){i, j};

            Coords *coords = malloc(sizeof(Coords));
            *coords = (Coords){start_coords->row, start_coords->col};

            Direction *last_move = NULL;

            path = new_hashset();

            bool loop_found = false;

            /* move in one direction until dead-end or loop */
            while (true) {
                if (hashset_contains(processed, *coords) && !hashset_contains(path, *coords)) {
                    // Dead end
                    break;
                }

                hashset_add(path, *coords);
                hashset_add(processed, *coords);

                Trace *trace = get_trace(grid, coords->row, coords->col);
                Direction *next_move = follow_trace(trace, coords, last_move);

                if (!next_move) {
                    // dead end
                    break;
                }

                Coords *next_coords = new_coords_in_direction(*coords, *next_move);

                if (last_move)
                    free(last_move);

                last_move = next_move;

                free(coords);
                coords = next_coords;

                if (hashset_contains(path, *next_coords)) {
                    loop_found = true;
                    break;
                }
            }

            free(coords);
            free(start_coords);

            if (loop_found) {
                free_hashset(processed);
                *loop = path;
                return;
            }

            free_hashset(path);
        }
    }
}

int check_assumption(const Grid *grid_ref, Coords coords, Direction dir, EdgeState state, int n, int trace_count,
        char *out, bool verbose) {
    Grid *grid = copy_grid(grid_ref);
    int res = update_trace_edge(grid, coords, dir, state);
    assert(res > 0);

    // bool verbose = true;
    // out += sprintf(out, "------ assumption %d ------\n", n);

    sync_trace_edges(grid);

    if (verbose) {
        HashMap map = new_hashmap();
        char key[8];
        char *color = malloc(10);
        strcpy(color, "\e[30;43m");
        hashmap_set(map, create_hashset_key(coords, key), (void*)color, free);
        // print_grid_v2(grid, 1, map);
        fmt_grid(grid, map, &out);
        // out += sprintf(out, "------ assumption %d ------\n", n);
        free_hashmap(map, free);
        // if (verbose) {
        // }

        static char *cyan = "\e[36m";
        static char *reset =  "\e[0m";

        // out += sprintf(out, "  " "%s" "│" "%s" "   \n", cyan, reset);
        out += sprintf(out, "  " "%s" "↓" "%s" "   \n", cyan, reset);
        // out += sprintf(out, "resolving\n");
        // if (verbose) printf("resolving\n");
    }


    bool modified = true;
    while (modified) {
        modified = false;
        res = propagate_connections(grid);
        if (res > 0) modified = true;
        res = sync_trace_edges(grid);
        if (res > 0) modified = true;
    }

    HashSet loop = NULL;
    search_for_loops(grid, &loop);
    if (loop) {
        HashMap highlight = new_hashmap();
        char key[8];
        char *color = "\e[31m";
        int loop_len = 0;
        for (int i = 0; i < HASHMAP_SIZE; i++) {
            HNode *node = loop[i];
            while (node) {
                HNode *next = node->next;
                hashmap_set(highlight, node->key, (void*)color, free);
                loop_len++;
                node = next;
            }
        }

        if (loop_len == trace_count) {
            if (verbose) fmt_grid(grid, NULL, &out);
            return 0; // reached goal
        }

        if (verbose) fmt_grid(grid, highlight, &out);

        // if (verbose) print_grid_v3(grid, 1, highlight);
        free_hashmap(highlight, free_dummy);
        free_hashset(loop);
        return 1;
    } else {

        if (verbose) fmt_grid(grid, NULL, &out);
        // out += sprintf(out, "No loop found\n");
        // if (verbose) printf();
        return 0;
    }

    free_grid(grid);
}

Coords *get_branch(Grid *grid) {
    // Coords *coords = NULL;
    for (int i = 0; i < grid->h; i++) {
        for (int j = 0; j < grid->w; j++) {
            Tile *tile = &grid->tiles[i][j];
            if (tile->type != TRACE) continue;
            Trace *trace = tile->val;
            if (get_num_possibilities(trace) == 2) {
                Coords *coords = malloc(sizeof(Coords));
                *coords = (Coords){i, j};
                return coords;
                // coords = malloc(sizeof(Coords));
                // *coords = (Coords){i, j};
                // break;

            }
        }
        // if (coords) break;
    }
    return NULL;
}

void resolve_grid(Grid *grid) {
    int res;
    bool modified = true;
    while (modified) {
        modified = false;
        res = propagate_connections(grid);
        if (res > 0) modified = true;
        res = sync_trace_edges(grid);
        if (res > 0) modified = true;
    }
}

int main() {
    char *sample2 =
        "...#..\n"
        "......\n"
        "F...F.\n"
        "L..7..\n"
        "......\n"
        "...#..\n";

    // char *contents = (char*)malloc(1);
    char *contents = read_file("../inputs/day9.txt");

    // grid = parse_grid(sample3, &w, &h);

    bool verbose = false;

    int w, h;

    const char **raw_grid = parse_raw_grid(contents, &w, &h);
    // const char **raw_grid = parse_raw_grid(sample2, &w, &h);

    Grid *grid = new_grid(raw_grid, w, h);
    free_raw_grid(raw_grid, h);

    int trace_count = 0;
    for (int i = 0; i < grid->h; i++) {
        for (int j = 0; j < grid->w; j++) {
            Trace *trace = get_trace(grid, i, j);
            if (trace) trace_count++;
        }
    }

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

    resolve_grid(grid);

    if (verbose) print_grid_v3(grid, 1, NULL);

    while (true) {
        Coords *coords = get_branch(grid);
        if (!coords) break;

        Trace *trace = get_trace(grid, coords->row, coords->col);
        Direction *d = get_direction_with_edge_state(trace, UNKNOWN);

        char *out1 = malloc(100000);
        char *out2 = malloc(100000);

        int res1 = check_assumption(grid, *coords, *d, CONNECTED, 1, trace_count, out1, verbose);
        int res2 = check_assumption(grid, *coords, *d, BLOCKED, 2, trace_count, out2, verbose);

        if (verbose) {
            char *ptr;
            char *line = strtok_r(out1, "\n", &ptr);

            char *ptr2;
            char *line2 = strtok_r(out2, "\n", &ptr2);

            static char *cyan = "\e[36m";
            static char *reset =  "\e[0m";

            printf("  " "%s" "│└──────────────┐" "%s" "   \n", cyan, reset);

            while (line && line2) {
                printf("%s" "%*s" "%s" "\n", line, 10, " ", line2);
                line = strtok_r(NULL, "\n", &ptr);
                line2 = strtok_r(NULL, "\n", &ptr2);
            }
            while (line2) {
                printf("%*s" "%s" "\n", 16, " ", line2);
                line2 = strtok_r(NULL, "\n", &ptr2);
            }

            free(out1);
            free(out2);
        }

        assert(res1 != 0 || res2 != 0);
        if (res1 == 0) {
            int res = update_trace_edge(grid, *coords, *d, CONNECTED);
            assert(res > 0);
        } else {
            assert(res2 == 0);
            int res = update_trace_edge(grid, *coords, *d, BLOCKED);
            assert(res > 0);
        }

        sync_trace_edges(grid);
        resolve_grid(grid);

        if (verbose) {
            printf("\n");
            print_grid_v3(grid, 1, NULL);
        }

        free(coords);
        fprintf(stderr, ".");
        // printf(".");
    }
    printf("\n");
    print_grid_v3(grid, 1, NULL);
    printf("---\n");


}
