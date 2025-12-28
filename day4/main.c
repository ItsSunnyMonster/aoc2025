/*
 * SPDX-FileCopyrightText: 2025 SunnyMonster
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include "../common/file_util.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define HEIGHT 137
#define WIDTH 137

bool get_cell(const char *data, int x, int y) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
    return false;
  }

  char symbol = data[y * WIDTH + x];

  // printf("%i, %i: %c\n", x, y, symbol);

  return symbol == '@';
}

void set_cell(char *data, int x, int y, char new) { data[y * WIDTH + x] = new; }

bool is_cell_accessible(char *data, int x, int y, bool remove) {
  const int OFFSETS[8][2] = {{-1, -1}, {0, -1}, {1, -1}, {1, 0},
                             {1, 1},   {0, 1},  {-1, 1}, {-1, 0}};

  int counter = 0;

  for (int i = 0; i < 8; i++) {
    if (get_cell(data, x + OFFSETS[i][0], y + OFFSETS[i][1])) {
      counter++;
    }

    if (counter >= 4) {
      return false;
    }
  }

  if (remove)
    set_cell(data, x, y, '.');

  return true;
}

int main(void) {
  char *data;
  char *file_end;
  int fd;
  size_t size = open_file("data.txt", &data, &file_end, &fd);

  char buffer[WIDTH * HEIGHT];
  for (int i = 0; i < HEIGHT; i++) {
    memcpy(buffer + i * WIDTH, data + i * (WIDTH + 1), WIDTH);
  }

  uint64_t counter = 0;
  bool part_1_done = false;

  uint64_t counter_one_iteration = 0xFFFFFFFFFFFFFFFFULL;
  while (counter_one_iteration != 0) {
    if (!part_1_done && counter_one_iteration != 0xFFFFFFFFFFFFFFFFULL) {
      printf("part 1: %llu\n", counter_one_iteration);
      part_1_done = true;
    }

    counter_one_iteration = 0;
    for (int x = 0; x < WIDTH; x++) {
      for (int y = 0; y < HEIGHT; y++) {
        if (!get_cell(buffer, x, y))
          continue;

        if (is_cell_accessible(buffer, x, y, part_1_done)) {
          counter_one_iteration++;
          // printf("Cell %i, %i is accessible\n", x, y);
        }
      }
    }

    if (part_1_done)
      counter += counter_one_iteration;
  }

  printf("part 2: %llu\n", counter);

  clean_file(data, size, fd);
}
