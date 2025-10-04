#include <stdio.h>
#include <stdlib.h>
// #include <stdint.h>
// #include <math.h>
#include <errno.h>

#include "mp.h"

/**
 * Error handling
 */

char *mp_error = NULL;

void mperr(const char *format, ...) {
  char text[1024];
  va_list args;

  va_start(args, format);
  vsnprintf(text, 1024, format, args);
  va_end(args);

  if (mp_error) free(mp_error);
  mp_error = strdup(text);
}

const char *mp_get_error() { return mp_error; }

void mp_clear_error() {
  if (mp_error) free(mp_error);
  mp_error = NULL;
}

/**
 * Assignment and initialization operations
 */

MPNumber mp_new(void) {
  MPNumber z;
  mpfr_init2(z.value, PRECISION);
  return z;
}

MPNumber *mp_new_ptr(void) {
  MPNumber *z = malloc(sizeof(MPNumber));
  mpfr_init2(z->value, PRECISION);
  return z;
}

void mp_clear(MPNumber *z) {
  if (z != NULL) mpfr_clear(z->value);
}

void mp_free(MPNumber *z) {
  if (z != NULL) {
    mpfr_clear(z->value);
    free(z);
  }
}

/**
 *  Arithmetic operations
 */

void mp_add(const MPNumber *x, const MPNumber *y, MPNumber *z) {
  mpfr_add(z->value, x->value, y->value, ROUNDING);
}

void mp_subtract(const MPNumber *x, const MPNumber *y, MPNumber *z) {
  mpfr_sub(z->value, x->value, y->value, ROUNDING);
}