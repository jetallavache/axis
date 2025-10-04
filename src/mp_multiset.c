#include "mp_multiset.h"


MPError mp_solve_graphs_dataset(const char *expression, int scale,
                               double **array_x, double **array_f_x) {
  MPError error;
  Token *tokens;
  double *f_x, *_x;
  double y;

  tokens = tokenize(expression);

  f_x = malloc(sizeof(double) * (ACCURACY + 2));
  _x = malloc(sizeof(double) * (ACCURACY + 2));

  double x = -scale;

  double c = 0.0, e;

  double step = (2. * scale) / ACCURACY;

  for (int i = 0; i < ACCURACY + 1; i++) {
    if ((0.98 - x) < 0.0001) {
      printf("%d. (%f; %f) \n", i, _x[i], f_x[i]);
    }

    error = mp_equation_parse(tokens, x, &y);

    _x[i] = x;
    f_x[i] = y;

    // измерить расстояние между точками по y, если оно больше scale то делаем
    // разрыв

    // printf("prev %f  curr %f \n", f_x[i - 1], f_x[i]);

    printf("%d. (%f; %f) \n", i, _x[i], f_x[i]);

    // printf("Туту нас разрыв: (double) %f , scale: %d\n", f_x[i] - f_x[i - 1],
    // scale);

    // if (f_x[i - 1] == INFINITY || f_x[i] == INFINITY)
    //   printf("infiniti\n");

    // if (abs((int)f_x[i - 1]) + abs((int)f_x[i]) > scale)

    // как будто бы надо вклинить еще одну точку со значением inf !!!

    // а уже на стороне отрисовки проверять разрывы и рисовать линии бесконечно
    // вверх или низ

    // double __fastcall sum_kahan (const dvect_t &X) {
    //   double s=0.0, c=0.0;
    //   for (auto x: X) {
    //     double y = x + c;
    //     s = fast_two_sum (c, s, y);
    //   }
    //   return s;
    // }

    // double y = step + c;

    // x = fast_two_sum(&c, x, y);

    x = x + step;
  }

  // for (i = 0; i < ACCURACY / 2; i++) {
  //   error = _parser(tokens, x, &y);
  //   _x[i] = x;
  //   f_x[i] = y;
  //   printf("%d. (%f; %f) \n", i, _x[i], f_x[i]);
  //   x += step;
  // }

  // i = ACCURACY / 2;
  // x = 0;
  // error = _parser(tokens, x, &y);
  // _x[i] = x;
  // f_x[i] = y;
  // printf("%d. (%f; %f) \n", i, _x[i], f_x[i]);
  // x += step;

  // for (i = (ACCURACY / 2) + 1; i < ACCURACY + 1; i++) {
  //   error = _parser(tokens, x, &y);
  //   _x[i] = x;
  //   f_x[i] = y;
  //   printf("%d. (%f; %f) \n", i, _x[i], f_x[i]);
  //   x += step;
  // }

  for (Token *token = tokens; token->type != TOKEN_NONE; token++)
    free(token->value);
  free(tokens);

  *array_x = _x;
  *array_f_x = f_x;
  return error;
}