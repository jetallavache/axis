#ifndef SRC_CREDIT_H_
#define SRC_CREDIT_H_

#include <math.h>
#include <stdbool.h>

typedef enum { TYPE_ANNUITY, TYPE_DIFFERENTIATED } TypePayment;

typedef struct {
  double over_payment;
  double monthly_payment;
  double payment_first;
  double payment_last;
} CreditData;

double credit_calculator(double sum, int month, double perc, int type,
                         CreditData *prop);

#endif  // SRC_CREDIT_H_
