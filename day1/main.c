/*
 * SPDX-FileCopyrightText: 2025 SunnyMonster
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int math_mod(int a, int m) {
  int r = a % m;
  if (r < 0)
    r += m;
  return r;
}

int main(void) {
  FILE *p_Input = fopen("data.txt", "r");

  if (p_Input == NULL) {
    printf("File null");
    return -1;
  }

  char a_Line[8];

  int32_t dialPosition = 50;

  uint32_t zeroCountAfterTurn = 0;
  uint32_t zeroCountAfterClick = 0;

  while (fgets(a_Line, 8, p_Input) != NULL) {
    a_Line[strlen(a_Line) - 1] = '\0';
    if (a_Line[0] == 'L') {
      a_Line[0] = '-';
    } else if (a_Line[0] == 'R') {
      a_Line[0] = '+';
    } else {
      printf("Line %s does not start with R or L\n", a_Line);
      return -2;
    }

    int32_t change = strtol(a_Line, NULL, 10);

    if (change == 0)
      continue;

    bool isInitiallyZero = dialPosition == 0;

    dialPosition += change;

    // This includes if it becomes 0, which can only happen when the change
    // perfectly subtracts away the dial position.
    if (dialPosition <= 0 && !isInitiallyZero)
      zeroCountAfterClick++;

    zeroCountAfterClick += abs(dialPosition) / 100;

    dialPosition = math_mod(dialPosition, 100);

    if (dialPosition == 0)
      zeroCountAfterTurn++;
  }

  fclose(p_Input);

  printf("There were %u zeros after turns\n", zeroCountAfterTurn);
  printf("There were %u zeros after clicks\n", zeroCountAfterClick);

  return 0;
}
