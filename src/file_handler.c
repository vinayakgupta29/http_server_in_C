#include "include/file_handler.h"

char *read_file(const char *filename) {
  FILE *file = fopen(filename, "rb");
  if (file == NULL) {
    return NULL;
  }

  // Find file size
  fseek(file, 0, SEEK_END);
  long size = ftell(file);
  rewind(file);

  if (size < 0) {
    fclose(file);
    return NULL;
  }

  // +1 for the terminating '\0'
  char *buffer = malloc((size_t)size + 1);
  if (buffer == NULL) {
    fclose(file);
    return NULL;
  }

  size_t bytes_read = fread(buffer, 1, (size_t)size, file);
  fclose(file);

  if (bytes_read != (size_t)size) {
    free(buffer);
    return NULL;
  }

  buffer[size] = '\0';

  return buffer;
}
