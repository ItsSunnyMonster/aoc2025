#ifndef AOC2025_FILE_UTIL_H
#define AOC2025_FILE_UTIL_H

#include <stddef.h>

size_t open_file(const char *path, char **data, char **fileEnd, int *fd);
void clean_file(char *data, size_t size, int fd);

#endif // AOC2025_FILE_UTIL_H
