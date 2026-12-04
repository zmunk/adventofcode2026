#include <stdint.h>

#define FNV_OFFSET 14695981039346656037UL
#define FNV_PRIME 1099511628211UL

static uint64_t hash_coords(int row, int col) {
    uint64_t hash = FNV_OFFSET;
    hash ^= (uint64_t)row;
    hash *= FNV_PRIME;
    hash ^= (uint64_t)col;
    hash *= FNV_PRIME;
    return hash;
}
