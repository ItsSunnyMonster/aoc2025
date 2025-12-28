/*
 * SPDX-FileCopyrightText: 2025 SunnyMonster
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <stddef.h>
#include <stdio.h>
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

void clean_file(char *data, size_t size, int fd) {
  munmap(data, size);
  close(fd);
}
