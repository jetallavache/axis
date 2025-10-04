#ifndef SRC_DEPOSIT_H_
#define SRC_DEPOSIT_H_

#include <math.h>

typedef enum {
  CAPITALIZATION_NONE,
  CAPITALIZATION_UNSET,
  CAPITALIZATION_SET
} CapitalizationCheck;

typedef enum {
  PER_NONE,
  PER_ONCE_A_DAY,
  PER_ONCE_A_MONTH,
  PER_ONCE_A_QUARTER
} PeriodicityType;

typedef enum {
  PAR_NONE,
  PAR_ONE_TIME,
  PAR_ONCE_A_MONTH,
  PAR_ONCE_A_QUARTER
} PartialType;

typedef struct {
  CapitalizationCheck capitalization_check;
  PeriodicityType periodicity_payments_type;
  PartialType partial_deposits_type;
  PartialType partial_withdrawal_type;

} DepositTypes;

typedef struct {
  double deposit_amount;
  int deposit_term;
  double interest_rate;
  double tax_rate;
  double tax_amount;

  double amount_partial_deposits;
  double amount_partial_withdrawals;

} DepositData;

double deposit_calculator(DepositTypes deposit_type, DepositData deposit_data,
                          double *tax);
DepositTypes deposit_types_init();
DepositData deposit_data_init();

#endif  // SRC_DEPOSIT_H_
