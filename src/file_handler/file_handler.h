#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

typedef struct File {
  int fd;
  char* buffer;
  off_t size;
  const char* path;
  int error;
  int cursor;
} File;

File open_file(const char* path, int flags, int modes);
void read_file(File* file);
void close_file(File* file);
void print_file(File* file);

#endif