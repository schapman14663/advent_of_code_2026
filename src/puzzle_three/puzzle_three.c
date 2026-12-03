#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int puzzle_three() {
  FILE *file = fopen("DELETED", "r");
  if (file == NULL) {
    perror("Failed to open file");
    return -1;
  }

  int c;
  int total_row = 0;
  int total_col = 0;
  int current_col = 0;
  while ((c = fgetc(file)) != EOF) {
    if (c != '\n' && total_row < 1) {
      total_col++;
    }

    if (c != '\n') {
      current_col++;
    }

    if (c == '\n' && current_col > 0) {
      total_row++;
      current_col = 0;
    }
  }

  printf("Rows: %d\n", total_row);
  printf("Columns: %d\n", total_col);

  char grid[total_row][total_col];
  int current_row = 0;
  current_col = 0; // just to be sure

  rewind(file);

  while ((c = fgetc(file)) != EOF) {
    if (c != '\n') {
      grid[current_row][current_col] = c;
      current_col++;
    }

    if (c == '\n' && current_col > 0) {
      current_row++;
      current_col = 0;
    }
  }

  fclose(file);

  int square_count = 0;
  bool allow_rotated = true;

  for (int i = 0; i < total_row; i++) {
    for (int j = 0; j < total_col; j++) {
      // printf("%c\n", grid[i][j]);

      if (grid[i][j] != '#') {
        continue;
      }

      int max_i2 = allow_rotated ? total_row : i + 1;
      for (int i2 = i; i2 < max_i2; i2++) {
        for (int j2 = j + 1; j2 < total_col; j2++) {
          if (grid[i2][j2] != '#') {
            continue;
          }

          int dist_i = i2 - i;
          int dist_j = j2 - j;

          int c3_i = i2 + dist_j;
          int c3_j = j2 - dist_i;

          int c4_i = i + dist_j;
          int c4_j = j - dist_i;

          if (c3_i >= 0 && c3_i < total_row && c3_j >= 0 && c3_j < total_col &&
              c4_i >= 0 && c4_i < total_row && c4_j >= 0 && c4_j < total_col) {
            if (grid[c3_i][c3_j] == '#' && grid[c4_i][c4_j] == '#') {
              square_count++;
            }
          }
        }
      }
    }
  }

  printf("Squares found: %d\n", square_count);
  return 0;
}
