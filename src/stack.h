#ifndef SRC_STACK_H_
#define SRC_STACK_H_

typedef struct Stack Stack;

struct Stack {
  const void *value;
  Stack *next;
};

void stack_push(Stack **stack, const void *value);
const void *stack_pop(Stack **stack);
const void *stack_top(const Stack *stack);

#endif  // SRC_STACK_H_
