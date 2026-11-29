#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#define NUM_ROWS              (3)
#define NUM_COLS              (3)
#define BITS_PER_TILE         (2)
#define TILE_LOOKUP_BITMASK   ((1 << BITS_PER_TILE) - 1)
#define NUM_DIRECTIONS        (4)
#define NUM_TILES             (3)

typedef struct node node_t;

static const int DIRECTIONS[4][2] = {
  {0, 1},
  {1, 1},
  {1, 0},
  {1, -1}
};

typedef unsigned char row_t;

typedef enum tile {
  EMPTY,
  CIRCLE,
  CROSS
} tile_t;

typedef void (*simulate_move)(row_t*, node_t**, tile_t);

#endif
