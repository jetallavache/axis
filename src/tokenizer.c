#include "tokenizer.h"

const TNode NO_TOKEN = {TOKEN_NONE, NULL};

TNode *t_create_tokenizer(void) {
  TNode *tokens;

  tokens = (TNode *)malloc(sizeof *tokens);

  tokens->type = TOKEN_NONE;
  tokens->value = NULL;

  // tokens = &NO_TOKEN;

  return tokens;
}

/**
 * FIXME:
 *
 */

TNode *t_tokenize(TNode *tokens, const char *expression) {
  int length = 0;

  // TNode *tokens = malloc(sizeof *tokens);

  const char *c = expression;

  while (*c) {
    TNode token = {TOKEN_UNKNOWN, NULL};
    if (*c == '(') {
      token.value = strdup("(");
      token.type = TOKEN_OPEN_PARENTHESIS;
    }
    else if (*c == ')') {
      token.value = strdup(")");
      token.type = TOKEN_CLOSE_PARENTHESIS;
    }
    else if (strchr("!^*/%+-", *c)) {
      token.type = TOKEN_OPERATOR;
      token.value = strndup(c, 1);
    } else if (sscanf(c, "%m[mod]", &token.value)) {
      token.type = TOKEN_OPERATOR;
    } else if (sscanf(c, "%m[0-9.,]", &token.value)) {
      token.type = TOKEN_NUMBER;
    } else if (sscanf(c, "%m[x]", &token.value)) {
      token.type = TOKEN_VARIABLE;
    } else if (sscanf(c, "%m[A-Za-z]", &token.value)) {
      token.type = TOKEN_IDENTIFIER;
    }

    if (!isspace(*c)) {
      tokens = realloc(tokens, sizeof *tokens * (++length + 1));
      tokens[length - 1] = token;
    }
    c += token.value ? strlen(token.value) : 1;
  }

  tokens[length] = NO_TOKEN;

  return tokens;
}

void t_destroy_tokenizer(TNode *tokens) {
  for (TNode *token = tokens; token->type != TOKEN_NONE; token++)
    free(token->value);
  free(tokens);
}

const char *t_error_to_string(TError error) {
  switch (error) {
    case NO_ERROR:
      return "No error";

    case ERROR:
      return "Error";

    default:
      return "Default error";
  }
}

const char *t_type_to_string(TokenType type) {
  switch (type) {
    case TOKEN_NONE:
      return "TOKEN_NONE";

    case TOKEN_UNKNOWN:
      return "TOKEN_UNKNOWN";

    case TOKEN_OPEN_PARENTHESIS:
      return "TOKEN_OPEN_PARENTHESIS";

    case TOKEN_CLOSE_PARENTHESIS:
      return "TOKEN_CLOSE_PARENTHESIS";

    case TOKEN_OPERATOR:
      return "TOKEN_OPERATOR";

    case TOKEN_NUMBER:
      return "TOKEN_NUMBER";

    case TOKEN_IDENTIFIER:
      return "TOKEN_IDENTIFIER";

    case TOKEN_VARIABLE:
      return "TOKEN_VARIABLE";

    default:
      return "DEFAULT";
  }
}