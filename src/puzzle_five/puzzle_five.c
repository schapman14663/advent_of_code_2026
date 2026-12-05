#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int (*Operation)(int);

void add_unique(long long *seen, int *count, long long val) {
  for (int i = 0; i < *count; i++) {
    if (seen[i] == val)
      return;
  }
  seen[(*count)++] = val;
}

int convert_to_oct(int display) {
  if (display == 0) {
    return 0;
  }

  int octal = 0;
  int place = 1;

  while (display != 0) {
    octal += (display % 8) * place;
    display /= 8;
    place *= 10;
  }

  return octal;
}

int convert_ones_to_nines(int display) {
  char display_str[12];
  snprintf(display_str, sizeof(display_str), "%d", display);
  int len_display_str = strlen(display_str);

  for (int i = 0; i < len_display_str; i++) {
    if (display_str[i] == '1') {
      display_str[i] = '9';
    }
  }

  display = atoi(display_str);
  return display;
}

int multiply_display_by_five(int display) {
  display = display * 5;
  return display;
}

int multiply_display_by_nine(int display) {
  display = display * 9;
  return display;
}

int divide_display_by_three(int display) {
  display = display / 3;
  return display;
}

int append_six(int display) {
  display = (display * 10) + 6;
  return display;
}

int backspace(int display) {
  if (display == 0) {
    return 0;
  }

  display = display / 10;
  return display;
}

int append_nine(int display) {
  display = (display * 10) + 9;
  return display;
}

int convert_zeros_to_twos(int display) {
  char display_str[12];
  snprintf(display_str, sizeof(display_str), "%d", display);
  int len_display_str = strlen(display_str);

  for (int i = 0; i < len_display_str; i++) {
    if (display_str[i] == '0') {
      display_str[i] = '2';
    }
  }

  display = atoi(display_str);
  return display;
}

int puzzle_five() {
  Operation ops[] = {convert_to_oct,
                     convert_ones_to_nines,
                     multiply_display_by_five,
                     multiply_display_by_nine,
                     divide_display_by_three,
                     append_six,
                     backspace,
                     append_nine,
                     convert_zeros_to_twos};
  int num_ops = sizeof(ops) / sizeof(ops[0]);

  // Max possible states: 1 (0 presses) + 9 (1 press) + 81 (2 presses) + 729 (3
  // presses) = 820
  long long seen[820];
  int count = 0;

  // 0 button presses
  long long start = 0;
  add_unique(seen, &count, start);

  // 1, 2, and 3 button presses
  for (int i = 0; i < num_ops; i++) {
    long long step1 = ops[i](start);
    add_unique(seen, &count, step1);

    for (int j = 0; j < num_ops; j++) {
      long long step2 = ops[j](step1);
      add_unique(seen, &count, step2);

      for (int k = 0; k < num_ops; k++) {
        long long step3 = ops[k](step2);
        add_unique(seen, &count, step3);
      }
    }
  }

  // Sum all unique reachable numbers
  long long total_sum = 0;
  for (int i = 0; i < count; i++) {
    total_sum += seen[i];
  }

  printf("Unique numbers reached: %d\n", count);
  printf("Total sum: %lld\n", total_sum);
  return total_sum;
}

// --- BFS Solver for Part 2 ---
int puzzle_five_part_two(void) {
  Operation ops[] = {convert_to_oct,
                     convert_ones_to_nines,
                     multiply_display_by_five,
                     multiply_display_by_nine,
                     divide_display_by_three,
                     append_six,
                     backspace,
                     append_nine,
                     convert_zeros_to_twos};
  int num_ops = sizeof(ops) / sizeof(ops[0]);

  bool visited[10000] = {false};
  int queue[10000];
  int head = 0, tail = 0;

  // Start from 0
  visited[0] = true;
  queue[tail++] = 0;

  while (head < tail) {
    int curr = queue[head++];

    for (int i = 0; i < num_ops; i++) {
      long long next = ops[i](curr);

      // Safety feature: ignore if it exceeds 4 digits (> 9999)
      if (next >= 0 && next <= 9999 && !visited[next]) {
        visited[next] = true;
        queue[tail++] = (int)next;
      }
    }
  }

  // Sum all visited numbers
  long long total_sum = 0;
  for (int i = 0; i <= 9999; i++) {
    if (visited[i]) {
      total_sum += i;
    }
  }

  printf("Unique reachable numbers: %d\n", tail);
  printf("Part 2 Total Sum: %lld\n", total_sum);
  return total_sum;
}
