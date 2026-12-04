#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROWS 4000
#define COLS 100

int puzzle_four() {
  FILE *file = fopen("DELETED", "r");
  if (file == NULL) {
    perror("Failed to open file");
    return -1;
  }

  int c;
  char **barcodes;
  int current_row = 0;
  int current_col = 0;
  int longest = 0;

  barcodes = malloc(ROWS * sizeof(char *));

  while ((c = fgetc(file)) != EOF) {

    if (c == '\n') {
      if (current_col + 1 > longest) {
        longest = current_col + 1;
      }
      barcodes[current_row] = realloc(barcodes[current_row], current_col + 1);
      barcodes[current_row][current_col] = '\0';
      current_row++;
      current_col = 0;
    } else {
      if (current_col == 0) {
        barcodes[current_row] = malloc(COLS);
      }
      barcodes[current_row][current_col] = c;
      current_col++;
    }
  }
  barcodes = realloc(barcodes, sizeof(char *) * current_row);

  fclose(file);

  int total_instructions = 0;

  for (int i = 0; i < current_row; i++) {
    printf("%s\n", barcodes[i]);

    int len = strlen(barcodes[i]);

    for (int gap = 1; gap <= len; gap++) {
      bool valid = true;

      for (int offset = 0; offset < gap; offset++) {
        char expected_color = '?';

        for (int j = offset; j < len; j += gap) {
          char current_char = barcodes[i][j];

          if (current_char != '?') {
            if (expected_color == '?') {
              expected_color = current_char;
            } else if (current_char != expected_color) {
              valid = false;
              break;
            }
          }
        }
        if (!valid) {
          break;
        }
      }
      if (valid) {
        total_instructions += gap;
        break;
      }
    }
  }
  printf("total instructions: %d\n", total_instructions);

  for (int i = 0; i < current_row; i++) {
    free(barcodes[i]);
  }
  free(barcodes);

  return 0;
}
