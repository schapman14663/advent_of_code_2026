
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int puzzle_four_part_two() {
  FILE *file = fopen("DELETED", "r");
  if (file == NULL) {
    perror("Failed to open file");
    return -1;
  }

  int c;
  int capacity = 4096;
  int len = 0;
  char *barcode = malloc(capacity);

  while ((c = fgetc(file)) != EOF) {

    if (c == '\n') {
      continue;
    }

    if (len + 1 >= capacity) {
      capacity *= 2;
      barcode = realloc(barcode, capacity);
    }

    barcode[len] = c;
    len++;
  }
  barcode[len] = '\0';
  fclose(file);

  int total_instructions = 0;

  len = strlen(barcode);

  for (int gap = 1; gap <= len; gap++) {
    bool valid = true;

    for (int offset = 0; offset < gap; offset++) {
      char expected_color = '?';

      for (int j = offset; j < len; j += gap) {
        char current_char = barcode[j];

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
  printf("total instructions: %d\n", total_instructions);

  free(barcode);

  return 0;
}
