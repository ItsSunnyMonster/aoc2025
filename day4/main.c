#include "../common/file_util.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

const int HEIGHT = 137;
const int WIDTH = 137;

bool get_cell(const char *data, int x, int y) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
    return false;
  }

  char symbol = data[y * (WIDTH + 1) + x];

  // printf("%i, %i: %c\n", x, y, symbol);

  return symbol == '@';
}

bool is_cell_accessible(const char *data, int x, int y) {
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

  return true;
}

int main(void) {
  char *data;
  char *file_end;
  int fd;
  size_t size = open_file("data.txt", &data, &file_end, &fd);

  uint64_t counter = 0;

  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      if (!get_cell(data, x, y))
        continue;

      if (is_cell_accessible(data, x, y)) {
        counter++;
        // printf("Cell %i, %i is accessible\n", x, y);
      }
    }
  }

  printf("%llu\n", counter);

  clean_file(data, size, fd);
}
