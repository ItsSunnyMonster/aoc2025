/*
 * SPDX-FileCopyrightText: 2025 SunnyMonster
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include "../common/file_util.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

const uint8_t LINE_LENGTH = 100;

int max(int a, int b) { return a > b ? a : b; }

uint8_t process_line_1(char *pointer) {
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

uint64_t process_line_2(char *pointer) {
  // last character is null termination
  char digits[13] = {0};

  // Offset by one
  uint8_t previous_digit_indices[13] = {0};

  // Handle the first character
  // Load the first twelve characters into the digits
  for (uint8_t i = 0; i < 12; i++) {
    digits[i] = *(pointer + i);
    previous_digit_indices[i + 1] = i;
  }
  pointer++;

  // Pass through the whole line
  for (uint8_t i = 1; i < LINE_LENGTH; i++) {
    // Check if this digit is larger than any of the digits in the character
    // list. Importantly, we make sure that the previous digit must come before
    // this one in the line (the index of the previous digit must be smaller
    // than the current index)
    // Also, when we are at the end of the string, such as if we are on the last
    // character, the only possible digit it will be able to change would be the
    // 12th digit.
    uint8_t j_start = max((uint16_t)i - (LINE_LENGTH - 11) + 1, 0);
    for (uint8_t j = j_start; previous_digit_indices[j] < i && j < 12; j++) {
      // If the current value is larger than the stored digit
      if (*pointer > digits[j]) {
        // We update the digits to be the sequence after the current one.
        for (uint8_t k = j; k < 12; k++) {
          // We must subtract j since that offset is only used in the digits
          // array and not in the actual data.
          digits[k] = *(pointer + k - j);
          // k + 1 since the stored digit indices are offset by one.
          previous_digit_indices[k + 1] = i + k - j;
        }

        // We break out of the inner loop since one digit cannot be
        // simultaneously multiple digits
        break;
      }
    }

    // Step forward by one
    pointer++;
  }

  // // Handle the remainder
  // // There should in theory still be 11 characters left to process.
  // pointer--;
  // // Loop through the rest of the digits
  // for (uint8_t i = 1; i < 12; i++) {
  //
  //   for (uint8_t j = 1; j < 12; j++) {
  //     if (*(pointer + i) > digits[i]) {
  //       for (uint8_t j = i; j < 12; j++) {
  //         digits[j] = *(pointer + j);
  //         previous_digit_indices[j + 1] = LINE_LENGTH - 12 + j;
  //       }
  //     }
  //   }
  // }

  return strtol(digits, NULL, 10);
}

int main(void) {
  char *data;
  char *fileEnd;
  int fd;
  size_t size = open_file("data.txt", &data, &fileEnd, &fd);

  char *pointer = data;

  uint64_t part_1_accumulator = 0;
  uint64_t part_2_accumulator = 0;

  while (pointer < fileEnd) {
    uint8_t joltage1 = process_line_1(pointer);
    uint64_t joltage2 = process_line_2(pointer);
    part_1_accumulator += joltage1;
    part_2_accumulator += joltage2;

    // printf("Joltage: %llu\n", joltage);

    pointer += LINE_LENGTH + 1;
  }

  printf("Part 1 Joltage Sum: %llu\n", part_1_accumulator);
  printf("Part 2 Joltage Sum: %llu\n", part_2_accumulator);

  clean_file(data, size, fd);
}
