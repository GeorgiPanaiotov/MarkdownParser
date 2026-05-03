#ifndef LEXER_H
#define LEXER_H

#include "token.h"
#include "file_handler.h"
#include <stdlib.h>

#define INITIAL_CAPACITY 2
#define GROWTH_FACTOR 2

typedef struct TokenList {
  Token* tokens;
  int capacity;
  int count;
} TokenList;

TokenList list_init();
void list_push(TokenList* list, Token token);
void list_clean(TokenList* list);
const char* token_type_to_string(TokenType type);
void read_buffer(File* file, TokenList* list);
void consume_tokens(File* file, Token* token);

#endif