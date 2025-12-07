#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

size_t open_file(const char *path, char **data, char **fileEnd, int *fd) {
  *fd = open(path, O_RDONLY);
  if (*fd == -1) {
    perror("Error opening file");
    return 0;
  }

  struct stat st;
  if (fstat(*fd, &st) == -1) {
    perror("fstat");
    close(*fd);
    return 0;
  }

  size_t size = st.st_size;
  if (size == 0) {
    fprintf(stderr, "File is empty");
    close(*fd);
    return 0;
  }

  void *raw_data = mmap(NULL, size, PROT_READ, MAP_PRIVATE, *fd, 0);
  if (data == MAP_FAILED) {
    perror("mmap");
    close(*fd);
    return 0;
  }

  *data = raw_data;
  *fileEnd = raw_data + size;

  return size;
}

uint64_t bin2bcd(uint64_t input) {
  uint64_t out = 0;

  uint32_t leading_zeros = __builtin_clzll(input);
  uint32_t bit_length = 64 - leading_zeros;

  input <<= leading_zeros;

  for (uint32_t i = 0; i < bit_length; i++) {
    // Adding 3 to each nibble would cause anything >= 5 to have the top bit
    // set.
    // The maximum value for each nibble is 9, which will not overflow and wrap
    // around.
    uint64_t add_3 = out + 0x3333333333333333ULL;
    // Extract the top bit for each nibble
    uint64_t top_bit_mask = add_3 & 0x8888888888888888ULL;

    // Add 3 (0x0011) to every nibble greater than 5
    out += (top_bit_mask >> 3) * 3;

    // Shift everything left
    out <<= 1;
    // Put the top bit into the output register
    out += (input & 0x8000000000000000ULL) >> 63;
    input <<= 1;
  }

  return out;
}

bool shift_and_check(uint8_t step, uint64_t mask, uint8_t digits_len,
                     uint64_t bcd) {
  uint8_t digits_remaining = digits_len;

  for (uint8_t shift = step; shift < digits_len; shift += step) {
    uint64_t shifted = bcd >> shift * 4;
    if ((shifted & mask) != (bcd & mask))
      return false; // Not repeating
    digits_remaining -= step;
  }

  // We don't shift over completely since it will just give us all 0s.
  // Therefore there will be another step worth of nibbles at the end.
  digits_remaining -= step;

  // If after the shifting there are more digits left over, that means it does
  // not repeat.
  return digits_remaining == 0;
  // return true;
}

bool check_part1_validity(uint64_t bcd, uint8_t digits_len) {
  // If number of digits is odd, its not possible for it to be something
  // repeated twice.
  if ((digits_len & 1) != 0) {
    return false;
  }

  uint64_t lower_half = bcd >> digits_len / 2 * 4;

  if (bcd - lower_half == lower_half << digits_len / 2 * 4) {
    return true;
  }

  return false;
}

bool check_part2_validity(uint64_t bcd, uint8_t digits_len) {
  uint8_t max_step = digits_len / 2;

  // // == Lets our for loop know when to stop checking.
  // // (this would have to be half the number of nibbles or just over half if
  // the
  // // length is odd)
  // uint64_t mask_target = bcd;
  // // or every bit and saves it to bit 1
  // mask_target |= mask_target >> 1;
  // mask_target |= mask_target >> 2;
  // // discard everything bit the bit 1s of every nibble
  // mask_target &= 0x1111111111111111ULL;
  // // multiply by 0x1111 so that every nibble would be 0xF if it is not 0
  // mask_target *= 0xF;

  // Shift the mask right by just under half the number of non-empty nibbles
  // mask_target >>= digits_len / 2 * 4;
  // (When mask = mask_target we don't need to do checks anymore)

  // initialize to one nibble
  uint64_t mask = 0x000000000000000FULL;

  for (uint8_t step = 1; step <= max_step; step++) {
    if (shift_and_check(step, mask, digits_len, bcd))
      return true;

    // Add one more nibble
    mask = (mask << 4) + 0xF;
  }

  return false;
}

void process_range(uint64_t lower, uint64_t higher,
                   uint64_t *part_1_accumulator, uint64_t *part_2_accumulator) {
  // Inclusive
  for (uint64_t i = lower; i <= higher; i++) {
    uint64_t bcd = bin2bcd(i);

    uint8_t digits_len = 16 - __builtin_clzll(bcd) / 4;

    if (check_part1_validity(bcd, digits_len)) {
      *part_1_accumulator += i;
    }

    if (check_part2_validity(bcd, digits_len)) {
      *part_2_accumulator += i;
    }
  }
}

void clean_file(char *data, size_t size, int fd) {
  munmap(data, size);
  close(fd);
}

int main(void) {
  int fd;
  char *data;
  char *fileEnd;
  size_t size = open_file("data.txt", &data, &fileEnd, &fd);
  if (size == 0) {
    return 1;
  }

  char *pointer = data;

  uint64_t part_1_accumulator = 0;
  uint64_t part_2_accumulator = 0;

  // == Parse and call
  while (pointer < fileEnd) {
    char *numEnd;
    uint64_t lower = strtol(pointer, &numEnd, 10);
    pointer = numEnd + 1;
    uint64_t higher = strtol(pointer, &numEnd, 10);
    pointer = numEnd + 1;
    process_range(lower, higher, &part_1_accumulator, &part_2_accumulator);
  }

  printf("Part 1 Sum: %llu\n", part_1_accumulator);
  printf("Part 2 Sum: %llu\n", part_2_accumulator);

  clean_file(data, size, fd);
}
