#ifndef SRC_MP_MULTISET_H_
#define SRC_MP_MULTISET_H_

#include "tokenizer.h"
#include "mp_equation.h"

/**
 * Рассчитать наборы данных для построения графика функции 
 * 
 * get a dataset to plotting graph
 */

MPError mp_solve_graphs_dataset(const char *expression, int scale,
                               double **array_x, double **array_f_x);

#endif  // SRC_MP_MULTISET_H_