#ifndef GRAPH_H
#define GRAPH_H

#include "environment.h"

typedef struct node {
  tile_t winner;
  struct node *children[NUM_ROWS][NUM_COLS];
} node_t;

#endif
