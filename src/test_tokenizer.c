#include <locale.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tokenizer.h"

static int fails = 0;
static int passes = 0;

#ifndef __GNUC__
#define __attribute__(x)
#endif

static void pass(const char *format, ...) __attribute__((format(printf, 1, 2)));
static void fail(const char *format, ...) __attribute__((format(printf, 1, 2)));

static void pass(const char *format, ...) {
  va_list args;

  printf(" PASS: ");
  va_start(args, format);
  vprintf(format, args);
  va_end(args);
  printf("\n");

  passes += 1;
}

static void fail(const char *format, ...) {
  va_list args;

  printf("*FAIL: ");
  va_start(args, format);
  vprintf(format, args);
  va_end(args);
  printf("\n");
  fails++;
}

/*
static const char *error_code_to_string(MPErrorCode error) {
    static char error_string[1024];

    if (error != PARSER_ERR_MP)
        return mp_error_code_to_string(error);

    snprintf(error_string, 1024, "PARSER_ERR_MP(\"%s\")", mp_get_error());
    return error_string;
}
*/

static void test(const char *expression, ...) {
  TNode *tokens;
  // TError terror;
  const char *expected_value;
  int expected_type;

  va_list args;

  va_start(args, expression);

  tokens = t_create_tokenizer();
  tokens = t_tokenize(tokens, expression);

  for (TNode *token = tokens; token->type != TOKEN_NONE; token++) {
    expected_type = va_arg(args, int);
    expected_value = va_arg(args, const char *);

    if ((int)token->type == expected_type && token->value != NULL &&
        expected_value != NULL && strcmp(token->value, expected_value) == 0) {
      pass("'\"%s\" (%s)' -> '\"%s\" (%s)'", token->value,
           t_type_to_string(token->type), expected_value,
           t_type_to_string((TokenType)expected_type));
    } else if ((int)token->type == expected_type && token->value == NULL &&
               expected_value == NULL) {
      pass("'\"%s\" (%s)' -> '\"%s\" (%s)'", token->value,
           t_type_to_string(token->type), expected_value,
           t_type_to_string((TokenType)expected_type));
    } else {
      fail("'\"%s\" (%s)', expected '\"%s\" (%s)'", token->value,
           t_type_to_string(token->type), expected_value,
           t_type_to_string((TokenType)expected_type));
    }
  }
  va_end(args);
  t_destroy_tokenizer(tokens);
}

/*
static void try(const char* string, bool result, bool expected)
{
    if ((result && !expected) || (!result && expected))
    {
        fail("%s -> %s, expected %s", string, expected ? "true" : "false",
result ? "true" : "false");
    }
    else
    {
        pass("%s -> %s", string, result ? "true" : "false");
    }
}
*/

/*
static int variable_is_defined(const char *name, void *data) {
    return strcmp (name, "x") == 0 || strcmp (name, "y") == 0;
}

static int get_variable(const char *name, MPNumber *z, void *data) {
    if (strcmp (name, "x") == 0) {
        mp_set_from_integer (2, z);
        return 1;
    }
    if (strcmp (name, "y") == 0) {
        mp_set_from_integer (3, z);
        return 1;
    }
    return 0;
}
*/

/**
 * TOKEN_NONE = 0
 * TOKEN_UNKNOWN = 1
 * TOKEN_OPEN_PARENTHESIS = 2
 * TOKEN_CLOSE_PARENTHESIS = 3
 * TOKEN_OPERATOR = 4
 * TOKEN_NUMBER = 5
 * TOKEN_IDENTIFIER = 6
 * TOKEN_VARIABLE = 7
 */
static void test_tokenizer(void) {
  test("sin(1)", 6, "sin", 2, "(", 5, "1", 3, ")");
  test("5+1.43-x", 5, "5", 4, "+", 5, "1.43", 4, "-", 7, "x");
}

int main(void) {
  setlocale(LC_ALL, "C");

  test_tokenizer();

  if (fails == 0) printf("Passed all %i tests\n", passes);

  return fails;
}
