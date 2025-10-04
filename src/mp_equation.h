#ifndef SRC_MP_EQUATION_H_
#define SRC_MP_EQUATION_H_

/*
#include <ctype.h>
#include <glib-object.h>
#include <gtk/gtk.h>

#include <math.h>

#include <stdbool.h>
#include <stddef.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
*/

#include "mp.h"
#include "stack.h"
#include "tokenizer.h"

/*
  #define ACCURACY 1000

  #define c_round(x) round(x * 10e14) / 10e14

  #ifdef __APPLE__

  #elif __linux__

  #define M_E 2.71828182845904523536
  #define M_PI 3.14159265358979323846

  #elif _WIN32
  #error Platform WIN32 not supported

  #else
  #error Platform not support
  #endif
 */

typedef enum {
  ERROR_NONE = 0,
  ERROR_SYNTAX,
  ERROR_OPEN_PARENTHESIS,
  ERROR_CLOSE_PARENTHESIS,
  ERROR_UNRECOGNIZED,
  ERROR_NO_INPUT,
  ERROR_UNDEFINED_FUNCTION,
  ERROR_FUNCTION_ARGUMENTS,
  ERROR_UNDEFINED_CONSTANT
} MPError;

typedef enum { OPERATOR_OTHER, OPERATOR_UNARY, OPERATOR_BINARY } OperatorArity;

typedef enum {
  OPERATOR_NONE,
  OPERATOR_LEFT,
  OPERATOR_RIGHT
} OperatorAssociativity;

typedef struct {
  short id;
  char *symbol;
  int precedence;
  OperatorArity arity;
  OperatorAssociativity associativity;
} Operator;

/**
 * @param expression The formula in infix notation
 * @param result Calculated value of the mpfr_t type
 * @param var The value for substitution in x
 * @return MPError code
 */
MPError mp_solve(const char *expression, MPNumber *result, MPNumber var);

MPError mp_equation_parse(TNode *tokens, double x, double *f_x);

const char *mp_error_to_string(MPError error);

#endif  // SRC_MP_EQUATION_H_
