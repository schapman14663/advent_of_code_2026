#include "kv.h"
#include <stdio.h>
#include <stdlib.h>

int puzzle_two() {
  FILE *file = fopen("DELETED", "r");
  if (file == NULL) {
    perror("Failed to open file");
    return -1;
  }

  kv_t *puzzle_two_table = kv_init(6);

  kv_put(puzzle_two_table, "r", "1");
  kv_put(puzzle_two_table, "o", "2");
  kv_put(puzzle_two_table, "y", "3");
  kv_put(puzzle_two_table, "g", "4");
  kv_put(puzzle_two_table, "b", "5");
  kv_put(puzzle_two_table, "v", "6");

  kv_t *puzzle_two_part_two_table = kv_init(6);

  kv_put(puzzle_two_part_two_table, "r", "0");
  kv_put(puzzle_two_part_two_table, "o", "0");
  kv_put(puzzle_two_part_two_table, "y", "0");
  kv_put(puzzle_two_part_two_table, "g", "0");
  kv_put(puzzle_two_part_two_table, "b", "0");
  kv_put(puzzle_two_part_two_table, "v", "0");

  int part_one_steps = 4;
  int part_two_steps = 6;

  int c;
  int count = 0;
  while ((c = fgetc(file)) != EOF) {

    printf("Current Char: %c ", c);
    char current_key[2] = {(char)c, '\0'};
    char *current_value = kv_get(puzzle_two_table, current_key);

    int next = fgetc(file);
    if (next != EOF) {
      printf("Next Char: %c\n", next);
      ungetc(next, file);
    } else {
      printf("\n");
    }
    char next_key[2] = {(char)next, '\0'};
    char *next_value = kv_get(puzzle_two_table, next_key);

    if (current_value != NULL) {
      // printf("Current Value: %d ", atoi(current_value));
      // printf("Next Value: %d\n", atoi(next_value));

      if (current_value != NULL && next_value != NULL) {
        int int_cv = atoi(current_value);
        int int_nv = atoi(next_value);

        if (int_cv > int_nv) {
          part_one_steps += 6 - (int_cv - int_nv);
        } else if (int_cv == int_nv) {
          part_one_steps += 6;
        } else {
          part_one_steps += int_nv - int_cv;
        }
      }
      printf("%d\n", part_one_steps);
    }

    // Part 2 logic
    if (current_value != NULL) {
      char *existing = kv_get(puzzle_two_part_two_table, current_key);
      int value_count = existing ? atoi(existing) + 1 : 1;
      char count_str[16];
      snprintf(count_str, sizeof(count_str), "%d", value_count);

      kv_put(puzzle_two_part_two_table, current_key, count_str);
    }
  }

  for (int i = 0; i < puzzle_two_part_two_table->capacity; i++) {
    if (puzzle_two_part_two_table->entries[i].key != NULL) {
      printf("key: %s, count: %s\n", puzzle_two_part_two_table->entries[i].key,
             puzzle_two_part_two_table->entries[i].value);
    }
  }

  int red_steps = atoi(kv_get(puzzle_two_part_two_table, "r")) * 6;
  int orange_steps = (atoi(kv_get(puzzle_two_part_two_table, "o")) - 1) * 6;
  int green_steps = (atoi(kv_get(puzzle_two_part_two_table, "g")) - 1) * 6;
  int blue_steps = (atoi(kv_get(puzzle_two_part_two_table, "b")) - 1) * 6;
  int violet_steps = (atoi(kv_get(puzzle_two_part_two_table, "v")) - 1) * 6;

  int total_steps_part_two = red_steps + 5 + violet_steps + 5 + blue_steps + 5 +
                             green_steps + 4 + orange_steps;

  printf("%d\n", total_steps_part_two);

  fclose(file);
  kv_free(puzzle_two_table);
  kv_free(puzzle_two_part_two_table);
  return 0;
}
