#include "../common/file_util.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

const uint8_t LINE_LENGTH = 100;

uint8_t process_line(char *pointer) {
  char max = 0;
  char second = 0;

  for (uint8_t i = 0; i < LINE_LENGTH - 1; i++) {
    if (*pointer > max) {
      max = *pointer;
      second = *(pointer + 1);
    } else if (*pointer > second) {
      second = *pointer;
    }

    pointer++;
  }

  // Handle the last character
  if (*pointer > second) {
    second = *pointer;
  }

  return (max - 0x30) * 10 + second - 0x30;
}

int main(void) {
  char *data;
  char *fileEnd;
  int fd;
  size_t size = open_file("data.txt", &data, &fileEnd, &fd);

  char *pointer = data;

  uint64_t accumulator = 0;

  while (pointer < fileEnd) {
    accumulator += process_line(pointer);

    pointer += LINE_LENGTH + 1;
  }

  printf("Joltage Sum: %llu\n", accumulator);

  clean_file(data, size, fd);
}
