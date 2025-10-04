#ifndef SRC_TOKENIZER_H_
#define SRC_TOKENIZER_H_

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
  TOKEN_NONE,
  TOKEN_UNKNOWN,
  TOKEN_OPEN_PARENTHESIS,
  TOKEN_CLOSE_PARENTHESIS,
  TOKEN_OPERATOR,
  TOKEN_NUMBER,
  TOKEN_IDENTIFIER,
  TOKEN_VARIABLE
} TokenType;

typedef struct {
  TokenType type;
  char *value;
} TNode;

typedef enum { NO_ERROR = 0, ERROR } TError;

TNode *t_create_tokenizer(void);

void t_destroy_tokenizer(TNode *tokens);

TNode *t_tokenize(TNode *tokens, const char *expression);

const char *t_error_to_string(TError error);
const char *t_type_to_string(TokenType type);

#endif  // SRC_TOKENIZER_H_