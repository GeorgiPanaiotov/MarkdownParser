#include "lexer.h"

TokenList list_init()
{
  TokenList list;
  list.capacity = INITIAL_CAPACITY;
  list.count = 0;
  list.tokens = malloc(sizeof(Token) * list.capacity);
  return list;
}

void list_push(TokenList *list, Token token)
{
  if (list->capacity == list->count) {
    list->capacity *= GROWTH_FACTOR;
    list->tokens = realloc(list->tokens, sizeof(Token) * list->capacity);
  }
  list->tokens[list->count] = token;
  list->count++;
}

void list_clean(TokenList *list)
{
  free(list->tokens);
}

const char* token_type_to_string(TokenType type)
{
  switch (type)
  {
  case TOKEN_HEADING1: return "HEADING 1";
  case TOKEN_HEADING2: return "HEADING 2";
  case TOKEN_HEADING3: return "HEADING 3";
  case TOKEN_HEADING4: return "HEADING 4";
  case TOKEN_BLOCKQUOTE: return "BLOCKQUOTE";
  case TOKEN_BOLD: return "BOLD";
  case TOKEN_CODE: return "CODE";
  case TOKEN_IMAGE: return "IMAGE";
  case TOKEN_ITALIC: return "ITALIC";
  case TOKEN_LINEBREAK: return "LINEBREAK";
  case TOKEN_LINK: return "LINK";
  case TOKEN_LIST_ORDERED: return "ORDERED LIST";
  case TOKEN_LIST_UNORDERED: return "UNORDERED LIST";
  case TOKEN_PARAGRAPH: return "PARAGRAPH";
  default: return "UNKNOWN";
  }
}

void read_buffer(File* file, TokenList *list)
{
  while (file->buffer[file->cursor] != '\0')
  {
    Token token;
    token.length = 0;
    token.type = TOKEN_UNKNOWN;
    token.value = &file->buffer[file->cursor];

    switch (file->buffer[file->cursor])
    {
    case '#':
    {
      int heading = TOKEN_HEADING1;
      file->cursor++;
      while (file->buffer[file->cursor] == '#')
      {
        heading++;
        file->cursor++;
      }
      token.type = heading;
      token.value = &file->buffer[file->cursor];

      consume_tokens(file, &token);
      break;
    }
    default:
    {
      token.type = TOKEN_PARAGRAPH;
      token.value = &file->buffer[file->cursor];
      consume_tokens(file, &token);
      
      break;
    }
    }
    list_push(list, token);
    file->cursor++;
  }
  
}

void consume_tokens(File *file, Token* token)
{
  while (file->buffer[file->cursor] != '\n' && file->buffer[file->cursor] != '\0') 
  {
    file->cursor++;
    token->length++;
  }
}
