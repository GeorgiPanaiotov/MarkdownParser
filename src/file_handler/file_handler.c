#include "file_handler.h"

File open_file(const char *path, int flags, int modes)
{
  File file;
  file.path = path;
  file.cursor = 0;
  file.error = 0;

  int ifd = open(path, flags, modes);
  if (ifd == -1) {
    printf("There was an error while opening file: %s", path);
    file.error = -1;
    return file;
  }

  file.fd = ifd;

  off_t file_size = lseek(file.fd, 0, SEEK_END);
  if (file_size == -1) {
    printf("There was an error while getting file length.");
    file.error = -1;
    close(file.fd);
    return file;
  }

  file.size = file_size;
  file.buffer = malloc(file_size + 1);
  file.error = 0;

  lseek(file.fd, 0, SEEK_SET);
  return file;
}

void read_file(File *file)
{
  ssize_t read_buffer;
  read_buffer = read(file->fd, file->buffer, file->size);
  if (read_buffer == -1) {
    printf("There was an error while reading the file");
    close(file->fd);
    file->error = -1;
  }
}

void close_file(File *file)
{
  free(file->buffer);
  close(file->fd);
}

void print_file(File *file)
{
  printf("%s\n", file->buffer);
}
