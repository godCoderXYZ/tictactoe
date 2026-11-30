#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "environment.h"
#include "graph.h"

// static int cnt = 0;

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

void print_tile_emoji(tile_t tile) {
  if (tile == CIRCLE) {
    printf("⭕");
  }
  else if (tile == CROSS) {
    printf("❌");
  }
  else if (tile == EMPTY) {
    printf("⬜");
  }
  else {
    printf("INVALID TILE");
  }
} /* print_tile_emoji() */

void print_tile_letter(tile_t tile, tile_t curr_plr) {
  assert((curr_plr == CIRCLE) || (curr_plr == CROSS));
  if (tile == curr_plr) {
    printf("W");
  }
  else if (tile == next_plr(curr_plr)) {
    printf("L");
  }
  else if (tile == EMPTY) {
    printf("D");
  }
  else {
    printf("INVALID TILE");
  }
} /* print_tile_letter() */

void print_board(row_t B[NUM_ROWS]) {
  assert(B);
  for (int r = 0; r < NUM_ROWS; r++) {
    for (int c = 0; c < NUM_COLS; c++) {
      print_tile_emoji(get_tile(B, r, c));
    }
    printf("\n");
  }
} /* print_board() */

void print_peek_board(row_t B[NUM_ROWS], node_t *curr, tile_t curr_plr) {
  assert(B);
  assert(curr);
  assert((curr_plr == CIRCLE) || (curr_plr == CROSS));
  for (int r = 0; r < NUM_ROWS; r++) {
    for (int c = 0; c < NUM_COLS; c++) {
      tile_t tile = get_tile(B, r, c);
      if (tile == EMPTY) {
        // check win condition of doing move on this EMPTY tile

        print_tile_letter(curr->children[r][c]->winner, curr_plr);
        continue;
      }
      print_tile_emoji(tile);
    }
    printf("\n");
  }
} /* print_peek_board() */

void play_move(row_t B[NUM_ROWS], tile_t curr_plr, int row, int col) {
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

tile_t check_win_condition(row_t B[NUM_ROWS]) {
  assert(B);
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

/*
 * Checks if the given board is full.
 * Importantly, does not check win condition.
 * So the full board could still either be a win or a draw, even if
 * it is full.
 */

int is_full(row_t B[NUM_ROWS]) {
  assert(B);
  for (int row = 0; row < NUM_ROWS; row++) {
    for (int col = 0; col < NUM_COLS; col++) {
      if (get_tile(B, row, col) == EMPTY) {
        return 0;
      }
    }
  }
  return 1;
} /* is_full() */

/*
 * This waits for an input from the player, ensures that it is valid,
 * then plays it.
 * It DOES NOT check if a win condition (or draw condition) has been reached.
 */

void simulate_plr_move(row_t B[NUM_ROWS], node_t **curr, tile_t curr_plr) {
  assert(curr);
  assert(B);
  assert((curr_plr == CIRCLE) || (curr_plr == CROSS));
  printf("Current Player: ");
  print_tile_text(curr_plr);
  printf("\nPlease input your move in the form row,col ");
  printf("(zero-indexed, left-to-right, top-to-down) or input -1 to peek.\n");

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

    int res = scanf("%d,%d", &row, &col);

    if ((res == 1) && (row == -1)) {
      // peek

      print_peek_board(B, *curr, curr_plr);
      valid_move = -1;
      continue;
    }

    // Check if move is valid

    if (res != 2) {
      valid_move = 0;
    }

    if (valid_move && ((row < 0) || (row >= NUM_ROWS))) {
      valid_move = 0;
    }
    if (valid_move && ((col < 0) || (col >= NUM_COLS))) {
      valid_move = 0;
    }

    // In this moment valid_move means in bounds, so we can use it to
    // safely short circuit

    if (valid_move && (get_tile(B, row, col) != EMPTY)) {
      valid_move = 0;
    }
  } while (valid_move != 1);

  *curr = (*curr)->children[row][col];
  play_move(B, curr_plr, row, col);
} /* simulate_plr_move() */

void simulate_cpu_move(row_t B[NUM_ROWS], node_t **curr, tile_t curr_plr) {
  assert(curr);
  assert(B);
  assert((curr_plr == CIRCLE) || (curr_plr == CROSS));
  printf("Current Player: ");
  print_tile_text(curr_plr);
  for (int row = 0; row < NUM_ROWS; row++) {
    for (int col = 0; col < NUM_COLS; col++) {
      if ((*curr)->children[row][col] == NULL) {
        continue;
      }

      // Now we consider if row, col is a good move.

      if ((*curr)->children[row][col]->winner == (*curr)->winner) {
        // then yes, this is the (non-unique) best move.

        play_move(B, curr_plr, row, col);
        *curr = (*curr)->children[row][col];
        printf("\nAI Joe plays %d,%d\n", row, col);
        return;
      }
    }
  }
} /* simulate_cpu_move() */

/*
 * Returns a positive integer if a is better than b in curr_plr's perspective.
 * Returns a negative integer if b is better than a in curr_plr's perspective.
 * Returns 0 if they are equally good in curr_plr's perspective.
 * curr_plr must be either CIRCLE or CROSS, and a and b must be valid tile_ts.
 */

int tile_cmp(tile_t a, tile_t b, tile_t curr_plr) {
  assert((curr_plr == CIRCLE) || (curr_plr == CROSS));
  assert((a >= 0) && (a < NUM_TILES));
  assert((b >= 0) && (b < NUM_TILES));
  if (a == b) {
    return 0;
  }
  if (a == curr_plr) {
    return 1;
  }
  if (b == curr_plr) {
    return -1;
  }
  tile_t opp = next_plr(curr_plr);
  if (a == opp) {
    return -1;
  }
  if (b == opp) {
    return 1;
  }
  assert(0);
  return 0;
} /* tile_cmp() */

void free_node(node_t **root) {
  assert(root);
  if (!*root) {
    // no-op

    return;
  }

  // free children

  for (int row = 0; row < NUM_ROWS; row++) {
    for (int col = 0; col < NUM_COLS; col++) {
      if ((*root)->children[row][col] == NULL) {
        continue;
      }
      free_node(&(*root)->children[row][col]);
    }
  }

  // free the root node itself

  free(*root);
  *root = NULL;
} /* free_node() */

node_t *generate_graph(row_t from[NUM_ROWS], tile_t curr_plr) {
  assert(from);
  assert((curr_plr == CIRCLE) || (curr_plr == CROSS));

  // Create new node.

  node_t *new = calloc(1, sizeof(node_t));
  assert(new);

  // cnt++;
  // printf("%d\n", cnt);

  tile_t win_condition = check_win_condition(from);
  if (win_condition != EMPTY) {
    new->winner = win_condition;
    return new;
  }
  assert(win_condition == EMPTY);
  if (is_full(from)) {
    // Counterintuitive sorry, but EMPTY winner means
    // draw which means the board is full...

    new->winner = EMPTY;
    return new;
  }
  for (int row = 0; row < NUM_ROWS; row++) {
    for (int col = 0; col < NUM_COLS; col++) {
      if (get_tile(from, row, col) != EMPTY) {
        continue;
      }

      // create copy of board for the child node.

      row_t *B = malloc(NUM_ROWS * sizeof(char));
      assert(B);
      memcpy(B, from, NUM_ROWS * sizeof(char));

      play_move(B, curr_plr, row, col);

      // Now we consider if row, col is a good move by
      // generating the graph we obtain from playing row,col

      new->children[row][col] = generate_graph(B, next_plr(curr_plr));
    }
  }

  // Idea: First do a pass on new->children to identify what win condition we
  // get from performing the best move (i.e. CIRCLE / CROSS / EMPTY).
  // Then we do another pass to prune all children who do not have that win
  // condition.

  tile_t best = next_plr(curr_plr);
  for (int row = 0; row < NUM_ROWS; row++) {
    for (int col = 0; col < NUM_COLS; col++) {
      if (new->children[row][col] == NULL) {
        continue;
      }
      if (tile_cmp(new->children[row][col]->winner, best, curr_plr) > 0) {
        best = new->children[row][col]->winner;
      }
    }
  }

  // Now for the second pass, we prune anything that is not best.

  // for (int row = 0; row < NUM_ROWS; row++) {
  //   for (int col = 0; col < NUM_ROWS; col++) {
  //     if (new->children[row][col] == NULL) {
  //       continue;
  //     }
  //     if (new->children[row][col]->winner != best) {
  //       free_node(&new->children[row][col]);
  //     }
  //   }
  // }

  new->winner = best;

  free(from);
  from = NULL;

  return new;
} /* generate_graph() */

simulate_move next_func(simulate_move curr_func) {
  if (curr_func == &simulate_cpu_move) {
    return &simulate_plr_move;
  }
  assert(curr_func == &simulate_plr_move);
  return simulate_cpu_move;
} /* next_func() */

int main() {
  // Allocate the empty board

  row_t *B = calloc(NUM_ROWS, sizeof(char));
  assert(B);

  // Initialize variables for the for loop

  tile_t curr_plr = CIRCLE;
  simulate_move curr_sim_func = NULL;
  tile_t win_condition = EMPTY;

  // Generate graph

  row_t *B_cpy = calloc(NUM_ROWS, sizeof(char));
  assert(B_cpy);
  node_t *root = generate_graph(B_cpy, CROSS);
  B_cpy = NULL;
  node_t *curr = root;

  // Ask player for who goes first.

  printf("Welcome to Tic Tac TOEEEEEEEE!\n");
  printf("------------------------------------------\n");
  printf("Input 1 to start first\n");
  printf("Input 2 for AI Joe to start first\n\n");

  int res = 0;
  scanf("%d", &res);
  while ((res != 1) && (res != 2)) {
    printf("Invalid input. Please input either 1 or 2.\n");
    scanf("%d", &res);
  }
  if (res == 1) {
    // player starts first.

    curr_sim_func = &simulate_cpu_move;
  }
  else {
    assert(res == 2);
    curr_sim_func = &simulate_plr_move;
  }

  // Print the empty board

  print_board(B);

  // Run game loop

  for (int moves = 0; ((win_condition = check_win_condition(B)) == EMPTY) &&
                       (moves < 9); moves++) {
    curr_plr = next_plr(curr_plr);
    curr_sim_func = next_func(curr_sim_func);
    curr_sim_func(B, &curr, curr_plr);
    printf("------------------------------------------\n");
    print_board(B);
  }

  // Celebration!

  if (win_condition != EMPTY) {
    print_tile_text(curr_plr);
    printf(" WINS!\n");
  }
  else {
    assert(is_full(B));
    printf("DRAW\n");
  }

  // Cleanup

  free_node(&root);
  free(B);

  return 0;
} /* main() */
