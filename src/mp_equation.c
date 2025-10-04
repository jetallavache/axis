#include "mp_equation.h"

MPError parse(const TNode *tokens, Stack **operands, Stack **operators,
              Stack **functions, double _var);
MPError push_operator(const Operator *operator, Stack **operands,
                      Stack **operators);
MPError push_multiplication(Stack **operands, Stack **operators);
void push_double(double x, Stack **operands);
double pop_double(Stack **operands);
MPError push_number(const char *value, Stack **operands);
MPError push_constant(const char *value, Stack **operands);
MPError apply_operator(const Operator *operator, Stack **operands);
MPError apply_unary_operator(const Operator *operator, Stack **operands);
MPError apply_function(const char *function, Stack **operands);
OperatorArity get_arity(char *symbol, const TNode *previous);
const Operator *get_operator(char *symbol, OperatorArity arity);

const Operator OPERATORS[] = {{0, "!", 1, OPERATOR_UNARY, OPERATOR_LEFT},
                              {1, "+", 3, OPERATOR_UNARY, OPERATOR_RIGHT},
                              {2, "-", 3, OPERATOR_UNARY, OPERATOR_RIGHT},
                              {3, "^", 2, OPERATOR_BINARY, OPERATOR_RIGHT},
                              {4, "*", 4, OPERATOR_BINARY, OPERATOR_LEFT},
                              {5, "/", 4, OPERATOR_BINARY, OPERATOR_LEFT},
                              {6, "mod", 4, OPERATOR_BINARY, OPERATOR_LEFT},
                              {7, "+", 5, OPERATOR_BINARY, OPERATOR_LEFT},
                              {8, "-", 5, OPERATOR_BINARY, OPERATOR_LEFT},
                              {9, "(", 6, OPERATOR_OTHER, OPERATOR_NONE}};

MPError mp_solve(const char *expression, MPNumber *result, MPNumber var) {
  TNode *tokens;
  MPError error;

  tokens = t_create_tokenizer();

  t_tokenize(tokens, expression);

  error = mp_equation_parse(tokens, x, result);

  t_destroy_tokenizer(tokens);

  return error;
}

MPError mp_equation_parse(TNode *tokens, double x, double *f_x) {
  Stack *operands = NULL, *operators = NULL, *functions = NULL;
  MPError error = ERROR_NONE;

  error = parser(tokens, &operands, &operators, &functions, x);

  if (operands) {
    *f_x = c_round(pop_double(&operands));
  } else if (error == ERROR_NONE) {
    error = ERROR_NO_INPUT;
  }

  while (operands) pop_double(&operands);
  while (operators) stack_pop(&operators);
  while (functions) stack_pop(&functions);

  return error;
}

const char *mp_error_to_string(MPError error) {
  switch (error) {
    case ERROR_NONE:
      return "No errors";
      break;
    case ERROR_SYNTAX:
      return "Syntax error";
      break;
    case ERROR_OPEN_PARENTHESIS:
      return "Missing parenthesis";
      break;
    case ERROR_CLOSE_PARENTHESIS:
      return "Extra parenthesis";
      break;
    case ERROR_UNRECOGNIZED:
      return "Unknown character";
      break;
    case ERROR_NO_INPUT:
      return "Empty expression";
      break;
    case ERROR_UNDEFINED_FUNCTION:
      return "Unknown function";
      break;
    case ERROR_FUNCTION_ARGUMENTS:
      return "Missing function arguments";
      break;
    case ERROR_UNDEFINED_CONSTANT:
      return "Unknown constant";
      break;
    default:
      return "Unknown error";
  }
}

/** private */

MPError parser(const TNode *tokens, Stack **operands, Stack **operators,
               Stack **functions, double _var) {
  MPError error = ERROR_NONE;
  for (const TNode *token = tokens, *previous = &NO_TOKEN, *next = token + 1;
       token->type != TOKEN_NONE; previous = token, token = next++) {
    switch (token->type) {
      case TOKEN_OPEN_PARENTHESIS:
        if (previous->type == TOKEN_CLOSE_PARENTHESIS)
          error = push_multiplication(operands, operators);

        stack_push(operators, get_operator("(", OPERATOR_OTHER));
        break;

      case TOKEN_CLOSE_PARENTHESIS: {
        bool found_parenthesis = false;
        while (*operators && error == ERROR_NONE && !found_parenthesis) {
          const Operator *operator = stack_pop(operators);
          if (strcmp(operator->symbol, "(") == 0)
            found_parenthesis = true;
          else
            error = apply_operator(operator, operands);
        }
        if (!found_parenthesis)
          error = ERROR_CLOSE_PARENTHESIS;
        else if (*functions)
          error = apply_function(stack_pop(functions), operands);
        break;
      }

      case TOKEN_OPERATOR:
        error = push_operator(
            get_operator(token->value, get_arity(token->value, previous)),
            operands, operators);
        break;

      case TOKEN_NUMBER:
        if (previous->type == TOKEN_CLOSE_PARENTHESIS ||
            previous->type == TOKEN_NUMBER ||
            previous->type == TOKEN_IDENTIFIER ||
            previous->type == TOKEN_VARIABLE)
          error = ERROR_SYNTAX;
        else {
          error = push_number(token->value, operands);

          if (next->type == TOKEN_OPEN_PARENTHESIS ||
              next->type == TOKEN_IDENTIFIER || next->type == TOKEN_VARIABLE)
            error = push_multiplication(operands, operators);
        }
        break;

      case TOKEN_IDENTIFIER:
        error = push_constant(token->value, operands);
        if (error == ERROR_UNDEFINED_CONSTANT &&
            next->type == TOKEN_OPEN_PARENTHESIS) {
          stack_push(functions, token->value);
          error = ERROR_NONE;
        } else if (next->type == TOKEN_OPEN_PARENTHESIS ||
                   next->type == TOKEN_IDENTIFIER) {
          error = push_multiplication(operands, operators);
        }
        break;

      case TOKEN_VARIABLE:
        if (previous->type == TOKEN_CLOSE_PARENTHESIS ||
            previous->type == TOKEN_VARIABLE ||
            previous->type == TOKEN_IDENTIFIER)
          error = ERROR_SYNTAX;
        else {
          push_double(_var, operands);
          error = ERROR_NONE;

          if (next->type == TOKEN_OPEN_PARENTHESIS ||
              next->type == TOKEN_IDENTIFIER)
            error = push_multiplication(operands, operators);
        }
        break;

      default:
        error = ERROR_UNRECOGNIZED;
    }
    if (error != ERROR_NONE) return error;
  }

  while (*operators && error == ERROR_NONE) {
    const Operator *operator = stack_pop(operators);
    if (strcmp(operator->symbol, "(") == 0)
      error = ERROR_OPEN_PARENTHESIS;
    else
      error = apply_operator(operator, operands);
  }
  return error;
}

MPError push_operator(const Operator *operator, Stack **operands,
                      Stack **operators) {
  if (!operator) return ERROR_SYNTAX;

  MPError error = ERROR_NONE;
  while (*operators && error == ERROR_NONE) {
    const Operator *stack_operator = stack_top(*operators);
    if (operator->arity == OPERATOR_UNARY ||
        operator->precedence < stack_operator->precedence ||
        (operator->associativity == OPERATOR_RIGHT &&
         operator->precedence == stack_operator->precedence))
      break;

    error = apply_operator(stack_pop(operators), operands);
  }
  stack_push(operators, operator);
  return error;
}

MPError push_multiplication(Stack **operands, Stack **operators) {
  return push_operator(get_operator("*", OPERATOR_BINARY), operands, operators);
}

void push_double(double x, Stack **operands) {
  double *pointer = malloc(sizeof *pointer);
  *pointer = x;
  stack_push(operands, pointer);
}

double pop_double(Stack **operands) {
  const double *pointer = stack_pop(operands);
  double x = *pointer;
  free((void *)pointer);
  return x;
}

MPError push_number(const char *value, Stack **operands) {
  gchar *end_pointer = NULL;
  double x = g_strtod(value, &end_pointer);
  if (value + strlen(value) != end_pointer) return ERROR_SYNTAX;
  push_double(x, operands);
  return ERROR_NONE;
}

MPError push_constant(const char *value, Stack **operands) {
  double x = 0.0;
  if (strcoll(value, "e") == 0)
    x = M_E;
  else if (strcoll(value, "pi") == 0)
    x = M_PI;
  else
    return ERROR_UNDEFINED_CONSTANT;
  push_double(x, operands);
  return ERROR_NONE;
}

MPError apply_operator(const Operator *operator, Stack **operands) {
  if (!operator || !*operands) return ERROR_SYNTAX;
  if (operator->arity == OPERATOR_UNARY)
    return apply_unary_operator(operator, operands);

  double y = pop_double(operands);
  if (!*operands) return ERROR_SYNTAX;
  double x = pop_double(operands);
  MPError error = ERROR_NONE;
  switch (operator->id) {
    case 3:
      x = pow(x, y);
      break;
    case 4:
      x = x * y;
      break;
    case 5:
      x = x / y;
      break;
    case 6:
      x = fmod(x, y);
      break;
    case 7:
      x = x + y;
      break;
    case 8:
      x = x - y;
      break;
    default:
      return ERROR_UNRECOGNIZED;
  }
  push_double(x, operands);
  return error;
}

MPError apply_unary_operator(const Operator *operator, Stack **operands) {
  double x = pop_double(operands);
  switch (operator->id) {
    case 1:
      break;
    case 2:
      x = -x;
      break;
    case 0:
      x = tgamma(x + 1);
      break;
    default:
      return ERROR_UNRECOGNIZED;
  }
  push_double(x, operands);
  return ERROR_NONE;
}

MPError apply_function(const char *function, Stack **operands) {
  if (!*operands) return ERROR_FUNCTION_ARGUMENTS;

  double x = pop_double(operands);

  if (strcoll(function, "abs") == 0)
    x = fabs(x);
  else if (strcoll(function, "sqrt") == 0)
    x = sqrt(x);
  else if (strcoll(function, "ln") == 0)
    x = log(x);
  else if (strcoll(function, "lg") == 0 || strcoll(function, "log") == 0)
    x = log10(x);
  else if (strcoll(function, "cos") == 0)
    x = cos(x);
  else if (strcoll(function, "sin") == 0)
    x = sin(x);
  else if (strcoll(function, "tan") == 0) {
    x = tan(x);
  } else if (strcoll(function, "asin") == 0)
    x = asin(x);
  else if (strcoll(function, "acos") == 0)
    x = acos(x);
  else if (strcoll(function, "atan") == 0)
    x = atan(x);
  else
    return ERROR_UNDEFINED_FUNCTION;
  push_double(x, operands);
  return ERROR_NONE;
}

OperatorArity get_arity(char *symbol, const TNode *previous) {
  if (strcmp(symbol, "!") == 0 || previous->type == TOKEN_NONE ||
      previous->type == TOKEN_OPEN_PARENTHESIS ||
      (previous->type == TOKEN_OPERATOR && strcmp(previous->value, "!") != 0))
    return OPERATOR_UNARY;
  return OPERATOR_BINARY;
}

const Operator *get_operator(char *symbol, OperatorArity arity) {
  for (size_t i = 0; i < sizeof OPERATORS / sizeof OPERATORS[0]; i++) {
    if (strcmp(OPERATORS[i].symbol, symbol) == 0 && OPERATORS[i].arity == arity)
      return &OPERATORS[i];
  }
  return NULL;
}
