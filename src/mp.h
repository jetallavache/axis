#ifndef SRC_MP_H_
#define SRC_MP_H_

#include <glib.h>
#include <glib/gi18n.h>
#include <mpfr.h>
#include <stdbool.h>
#include <stdint.h>

#ifndef __GNUC__
#define __attribute__(x)
#endif

/* Precision of mpfr_t type objects */
#define PRECISION 1000

/* Rounding mode for mpfr functions */
#define ROUNDING MPFR_RNDN

typedef struct {
  mpfr_t value;
} MPNumber;

typedef enum { MP_RADIANS = 0, MP_DEGREES, MP_GRADIANS } MPAngleUnit;

/* Error handling */
const char *mp_get_error(void);

void mp_clear_error(void);

void mperr(const char *format, ...) __attribute__((format(printf, 1, 2)));

/* Assignment and initialization operations */
MPNumber mp_new(void);

MPNumber *mp_new_ptr(void);

void mp_clear(MPNumber *z);

void mp_free(MPNumber *z);

/* Arithmetic operations */
void mp_add(const MPNumber *x, const MPNumber *y, MPNumber *z);

void mp_subtract(const MPNumber *x, const MPNumber *y, MPNumber *z);

// /* Returns:
//  *  0 if x == y
//  * <0 if x < y
//  * >0 if x > y
//  */
// int    mp_compare(const MPNumber *x, const MPNumber *y);

// /* Return true if the value is x == 0 */
// bool   mp_is_zero(const MPNumber *x);

// /* Return true if x < 0 */
// bool   mp_is_negative(const MPNumber *x);

// /* Return true if x is integer */
// bool   mp_is_integer(const MPNumber *x);

// /* Return true if x is a positive integer */
// bool   mp_is_positive_integer(const MPNumber *x);

// /* Return true if x is a natural number (an integer ≥ 0) */
// bool   mp_is_natural(const MPNumber *x);

// /* Return true if x has an imaginary component */
// bool   mp_is_complex(const MPNumber *x);

// /* Return true if x == y */
// bool   mp_is_equal(const MPNumber *x, const MPNumber *y);

// /* Return true if x ≥ y */
// bool   mp_is_greater_equal(const MPNumber *x, const MPNumber *y);

// /* Return true if x > y */
// bool   mp_is_greater_than(const MPNumber *x, const MPNumber *y);

// /* Return true if x ≤ y */
// bool   mp_is_less_equal(const MPNumber *x, const MPNumber *y);

// /* Return true if x < y */
// bool   mp_is_less_than(const MPNumber *x, const MPNumber *y);

// /* Sets z = |x| */
// void   mp_abs(const MPNumber *x, MPNumber *z);

// /* Sets z = −x */
// void   mp_invert_sign(const MPNumber *x, MPNumber *z);

// /* Sets z = x + y */
// void   mp_add(const MPNumber *x, const MPNumber *y, MPNumber *z);

// /* Sets z = x + y */
// void   mp_add_integer(const MPNumber *x, long y, MPNumber *z);

// /* Sets z = x − y */
// void   mp_subtract(const MPNumber *x, const MPNumber *y, MPNumber *z);

// /* Sets z = x × y */
// void   mp_multiply(const MPNumber *x, const MPNumber *y, MPNumber *z);

// /* Sets z = x × y */
// void   mp_multiply_integer(const MPNumber *x, long y, MPNumber *z);

// /* Sets z = x ÷ y */
// void   mp_divide(const MPNumber *x, const MPNumber *y, MPNumber *z);

// /* Sets z = x ÷ y */
// void   mp_divide_integer(const MPNumber *x, long y, MPNumber *z);

// /* Sets z = 1 ÷ x */
// void   mp_reciprocal(const MPNumber *, MPNumber *);

// /* Sets z = x mod 1 */
// void   mp_fractional_component(const MPNumber *x, MPNumber *z);

// /* Sets z = ln x */
// void   mp_ln(const MPNumber *x, MPNumber *z);

// /* Sets z = log_n x */
// void   mp_logarithm(long n, const MPNumber *x, MPNumber *z);

// /* Sets z = π */
// void   mp_get_pi(MPNumber *z);

// /* Sets z = e */
// void   mp_get_eulers(MPNumber *z);

// /* Sets z = i (√−1) */
// void   mp_get_i(MPNumber *z);

// /* Sets z = n√x */
// void   mp_root(const MPNumber *x, long n, MPNumber *z);

// /* Sets z = √x */
// void   mp_sqrt(const MPNumber *x, MPNumber *z);

// /* Sets z = x! */
// void   mp_factorial(const MPNumber *x, MPNumber *z);

// /* Sets z = x mod y */
// void   mp_modulus_divide(const MPNumber *x, const MPNumber *y, MPNumber *z);

// /* Sets z = x ^ y mod p */
// void mp_modular_exponentiation(const MPNumber *x, const MPNumber *y, const
// MPNumber *p, MPNumber *z);

// /* Sets z = x^y */
// void   mp_xpowy(const MPNumber *x, const MPNumber *y, MPNumber *z);

// /* Sets z = x^y */
// void   mp_xpowy_integer(const MPNumber *x, long y, MPNumber *z);

// /* Sets z = e^x */
// void   mp_epowy(const MPNumber *x, MPNumber *z);

// /* Sets z = x */
// void   mp_set_from_mp(const MPNumber *x, MPNumber *z);

// /* Sets z = x */
// void   mp_set_from_float(float x, MPNumber *z);

// /* Sets z = x */
// void   mp_set_from_double(double x, MPNumber *z);

// /* Sets z = x */
// void   mp_set_from_integer(long x, MPNumber *z);

// /* Sets z = x */
// void   mp_set_from_unsigned_integer(ulong x, MPNumber *z);

// /* Sets z = numerator ÷ denominator */
// void   mp_set_from_fraction(long numerator, long denominator, MPNumber *z);

// /* Sets z to be a uniform random number in the range [0, 1] */
// void   mp_set_from_random(MPNumber *z);

// /* Sets z from a string representation in 'text'.
//  * Returns true on success.
//  */
// bool   mp_set_from_string(const char *text, int default_base, MPNumber *z);

// /* Returns x as a native single-precision floating point number */
// float  mp_to_float(const MPNumber *x);

// /* Returns x as a native double-precision floating point number */
// double mp_to_double(const MPNumber *x);

// /* Returns x as a native integer */
// long mp_to_integer(const MPNumber *x);

// /* Returns x as a native unsigned integer */
// ulong mp_to_unsigned_integer(const MPNumber *x);

// /* Sets z = sin x */
// void   mp_sin(const MPNumber *x, MPAngleUnit unit, MPNumber *z);

// /* Sets z = cos x */
// void   mp_cos(const MPNumber *x, MPAngleUnit unit, MPNumber *z);

// /* Sets z = tan x */
// void   mp_tan(const MPNumber *x, MPAngleUnit unit, MPNumber *z);

// /* Sets z = sin⁻¹ x */
// void   mp_asin(const MPNumber *x, MPAngleUnit unit, MPNumber *z);

// /* Sets z = cos⁻¹ x */
// void   mp_acos(const MPNumber *x, MPAngleUnit unit, MPNumber *z);

// /* Sets z = tan⁻¹ x */
// void   mp_atan(const MPNumber *x, MPAngleUnit unit, MPNumber *z);

// void convert_to_radians(const MPNumber *x, MPAngleUnit unit, MPNumber *z);

// void convert_from_radians(const MPNumber *x, MPAngleUnit unit, MPNumber *z);

#endif  // SRC_MP_H
