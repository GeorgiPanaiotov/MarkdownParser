#include "file_handler.h"
#include "token.h"
#include "lexer.h"

int main(int argc, char* argv[]) {
  if (argc < 2) {
    printf("Insufficient arguments!\n");
    return -1;
  }

  File file = open_file(argv[1], O_RDONLY, S_IRUSR | S_IRGRP | S_IROTH);
  if (file.error) {
    printf("Unable to open file: %s\n", file.path);
    return -1;
  }
  
  read_file(&file);
  if (file.error) {
    return -1;
  }
  //print_file(&file);

  TokenList list = list_init();
  read_buffer(&file, &list);
  for (size_t i = 0; i < list.count; i++)
  {
    printf("%s: %.*s\n", token_type_to_string(list.tokens[i].type), list.tokens[i].length, list.tokens[i].value);
  }

  list_clean(&list);
  close_file(&file);
  return 0;
}