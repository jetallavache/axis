#ifndef SRC_MP_MULTISET_H_
#define SRC_MP_MULTISET_H_

#include "mp_equation.h"
#include "tokenizer.h"

/**
 * Рассчитать наборы данных для построения графика функции
 *
 * get a dataset to plotting graph
 */

typedef struct {
  /* data */
} Multiset;

MPError mp_generate_datasets(const char *expression, int scale,
                             double **array_x, double **array_f_x);

#endif  // SRC_MP_MULTISET_H_