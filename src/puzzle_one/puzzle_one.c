#include "kv.h"
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM 2000
// Identify the 3 most common numbers (IDs) in
// input.txt
int puzzle_one() {

  kv_t *puzzle_one_table = kv_init(16);

  FILE *file = fopen("DELETED", "r");
  if (file == NULL) {
    perror("Failed to open file");
    return -1;
  }

  size_t numbers[MAX_NUM];
  size_t count = 0;

  while (count < MAX_NUM && fscanf(file, "%zd", &numbers[count]) == 1) {
    count++;
  }

  fclose(file);

  printf("Successfully read %zu numbers.\n", count);

  char key_buf[32];
  char value_buf[32];
  for (size_t i = 0; i < count; i++) {

    snprintf(key_buf, sizeof(key_buf), "%zu", numbers[i]);

    char *existing = kv_get(puzzle_one_table, key_buf);
    int value_count = existing ? atoi(existing) + 1 : 1;

    snprintf(value_buf, sizeof(value_buf), "%d", value_count);
    kv_put(puzzle_one_table, key_buf, value_buf);
  }

  size_t count_2 = 0;
  char *first_key = NULL;
  char *second_key = NULL;
  char *third_key = NULL;
  char *fourth_key = NULL;
  char *fifth_key = NULL;
  char *sixth_key = NULL;

  int first_val = 0;
  int second_val = 0;
  int third_val = 0;
  int fourth_val = 1000;
  int fifth_val = 1000;
  int sixth_val = 1000;

  for (size_t i = 0; i < puzzle_one_table->capacity; i++) {
    if (puzzle_one_table->entries[i].key != NULL) {
      count_2++;

      int current_val = atoi(puzzle_one_table->entries[i].value);

      printf("slot[%zu]: key = %s, value = %s\n", i,
             puzzle_one_table->entries[i].key,
             puzzle_one_table->entries[i].value);

      // find most common values
      if (current_val > first_val) {
        third_val = second_val;
        third_key = second_key;

        second_val = first_val;
        second_key = first_key;

        first_val = current_val;
        first_key = puzzle_one_table->entries[i].key;

      } else if (current_val > second_val) {
        third_val = second_val;
        third_key = second_key;

        second_val = current_val;
        second_key = puzzle_one_table->entries[i].key;

      } else if (current_val > third_val) {
        third_val = current_val;
        third_key = puzzle_one_table->entries[i].key;
      }

      // find least common values
      if (current_val < sixth_val) {
        fourth_val = fifth_val;
        fourth_key = fifth_key;

        fifth_val = sixth_val;
        fifth_key = sixth_key;

        sixth_val = current_val;
        sixth_key = puzzle_one_table->entries[i].key;

      } else if (current_val < fifth_val) {
        fourth_val = fifth_val;
        fourth_key = fifth_key;

        fifth_val = current_val;
        fifth_key = puzzle_one_table->entries[i].key;

      } else if (current_val < fourth_val) {
        fourth_val = current_val;
        fourth_key = puzzle_one_table->entries[i].key;
      }
    }
  }
  printf("Most Populus Item: %s\n", first_key);
  printf("Second Most Populus Item: %s\n", second_key);
  printf("Third Most Populus Item: %s\n", third_key);

  int total_val = atoi(first_key) * atoi(second_key) * atoi(third_key);
  printf("Product of Popular Items: %d\n", total_val);

  printf("Least Populus Item: %s\n", sixth_key);
  printf("Second Least Populus Item: %s\n", fifth_key);
  printf("Third Least Populus Item: %s\n", fourth_key);

  int total_low_val = atoi(sixth_key) * atoi(fifth_key) * atoi(fourth_key);
  printf("Product of Unpopular Items: %d\n", total_low_val);

  printf("Number of entries in table: %zd\n", count_2);
  kv_free(puzzle_one_table);

  return 0;
}
