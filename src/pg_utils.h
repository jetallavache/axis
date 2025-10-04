#ifndef SRC_PG_UTILS_H_
#define SRC_PG_UTILS_H_

#include <gtk/gtk.h>
#include <math.h>

#include "pg_plot_enum.h"

void pg_util_draw_num(cairo_t* cr, double x, double y, double d,
                      PGPosition penalty);
void pg_util_draw_text(cairo_t* cr, double x, double y, char* t,
                       PGPosition penalty);
void pg_util_calc_num_extents(double d, int* width, int* height);
double pg_util_nice_num(double x, int round);
gboolean get_unit_to_pixel_factor(int window, gdouble min, gdouble max,
                                  gdouble* unit_to_pixel);

#endif  // SRC_PG_UTILS_H_
