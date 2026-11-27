#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

#define NUM_ROWS              (3)
#define NUM_COLS              (3)
#define BITS_PER_TILE         (2)
#define TILE_LOOKUP_BITMASK   ((1 << BITS_PER_TILE) - 1)
#define NUM_DIRECTIONS        (4)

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

int in_bounds(int row, int col) {
  if ((row < 0) || (row >= NUM_ROWS)) {
    return 0;
  }
  if ((col < 0) || (col >= NUM_COLS)) {
    return 0;
  }
  return 1;
} /* in_bounds() */

tile_t get_tile(row_t B[NUM_ROWS], int row, int col) {
  assert(B);
  assert((0 <= row) && (row < NUM_ROWS));
  assert((0 <= col) && (col < NUM_COLS));
  row_t my_row = B[row];

  // Each tile gets two bits. With three columns we require 6 bits which
  // fits within a char (8 bits).
  // TILE_LOOKUP_BITMASK corresponds to the zero-th column's data.

  return (my_row >> ((NUM_COLS - 1 - col) * BITS_PER_TILE)) & TILE_LOOKUP_BITMASK;
} /* get_tile() */

void print_board(row_t B[NUM_ROWS]) {
  assert(B);
  for (int r = 0; r < NUM_ROWS; r++) {
    for (int c = 0; c < NUM_COLS; c++) {
      switch (get_tile(B, r, c)) {
        case EMPTY: {
          printf("⬜");
          break;
        }
        case CIRCLE: {
          printf("⭕");
          break;
        }
        case CROSS: {
          printf("❌");
          break;
        }
      }
    }
    printf("\n");
  }
} /* print_board() */

tile_t next_plr(tile_t curr_plr) {
  assert((curr_plr == CIRCLE) || (curr_plr == CROSS));
  if (curr_plr == CIRCLE) {
    return CROSS;
  }
  return CIRCLE;
} /* next_plr() */

void print_tile_text(tile_t tile) {
  if (tile == CIRCLE) {
    printf("CIRCLE");
  }
  else if (tile == CROSS) {
    printf("CROSS");
  }
  else if (tile == EMPTY) {
    printf("EMPTY");
  }
  else {
    printf("INVALID TILE");
  }
} /* print_tile_text() */

void play_move(row_t B[3], tile_t curr_plr, int row, int col) {
  assert(B);
  assert((curr_plr == CIRCLE) || (curr_plr == CROSS));
  assert((0 <= row) && (row < NUM_ROWS));
  assert((0 <= col) && (col < NUM_COLS));
  assert(get_tile(B, row, col) == EMPTY);
  B[row] |= (curr_plr << ((NUM_COLS - 1) * BITS_PER_TILE)) >>
            (col * BITS_PER_TILE);
  assert((get_tile(B, row, col) == CIRCLE) ||
         (get_tile(B, row, col) == CROSS));
} /* play_move() */

/*
 * This waits for an input from the play, ensures that it is valid,
 * then plays it.
 * It DOES NOT check if a win condition (or draw condition) has been reached.
 */

void simulate_move(row_t B[3], tile_t curr_plr) {
  assert(B);
  assert((curr_plr == CIRCLE) || (curr_plr == CROSS));
  printf("Current Player: ");
  print_tile_text(curr_plr);
  printf("\nPlease input the current player's move in the form row,col ");
  printf("(zero-indexed, left-to-right, top-to-down)\n");

  int valid_move = 1;
  int row = 0;
  int col = 0;

  do {
    if (!valid_move) {
      printf("Invalid move. Please ensure that 0 <= row < %d ", NUM_ROWS);
      printf("and 0 <= col < %d, and that the tile at row,col ", NUM_COLS);
      printf("is empty\nTry again.\n");
    }
    valid_move = 1;

    // Wait for current player's input

    scanf("%d,%d", &row, &col);

    // Check if move is valid

    if ((row < 0) || (row >= NUM_ROWS)) {
      valid_move = 0;
    }
    if ((col < 0) || (col >= NUM_COLS)) {
      valid_move = 0;
    }
    if (get_tile(B, row, col) != EMPTY) {
      valid_move = 0;
    }
  } while (!valid_move);

  play_move(B, curr_plr, row, col);
} /* simulate_move() */

tile_t check_win_condition(row_t B[3]) {
  for (int row = 0; row < NUM_ROWS; row++) {
    for (int col = 0; col < NUM_COLS; col++) {
      tile_t curr = get_tile(B, row, col);
      if (curr == EMPTY) {
        continue;
      }
      assert((curr == CIRCLE) || (curr == CROSS));
      for (int i = 0; i < NUM_DIRECTIONS; i++) {
        if (!in_bounds(row + DIRECTIONS[i][0], col + DIRECTIONS[i][1]) ||
            !in_bounds(row + 2 * DIRECTIONS[i][0],
                       col + 2 * DIRECTIONS[i][1])) {
          continue;
        }
        if ((curr !=
             get_tile(B, row + DIRECTIONS[i][0], col + DIRECTIONS[i][1])) ||
            (curr !=
             get_tile(B, row + 2 * DIRECTIONS[i][0],
                      col + 2 * DIRECTIONS[i][1]))) {
          continue;
        }
        return curr;
      }
    }
  }
  return EMPTY;
} /* check_win_condition() */

int main() {
  row_t *B = calloc(NUM_ROWS, sizeof(char));
  assert(B);
  print_board(B);

  tile_t curr_plr = CIRCLE;
  tile_t win_condition = EMPTY;

  for (int moves = 0; ((win_condition = check_win_condition(B)) == EMPTY) &&
                       (moves < 9); moves++) {
    curr_plr = next_plr(curr_plr);
    simulate_move(B, curr_plr);
    print_board(B);
  }

  if (win_condition != EMPTY) {
    print_tile_text(curr_plr);
    printf(" WINS!\n");
  }
  else {
    printf("DRAW\n");
  }

  free(B);

  return 0;
} /* main() */
