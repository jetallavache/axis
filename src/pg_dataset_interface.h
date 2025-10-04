#ifndef SRC_PG_DATASET_H_
#define SRC_PG_DATASET_H_

#include <glib-object.h>

#include "pg_enum.h"

G_BEGIN_DECLS

#define PG_TYPE_DATASET (pg_dataset_get_type())

G_DECLARE_INTERFACE(PGDataset, pg_dataset, PG, DATASET, GObject)

typedef struct {
  PGDataset *dataset;

  gpointer state;
  gpointer p1;
  gpointer p2;
  gpointer p3;
} PGDatasetIter;

struct _PGDatasetInterface {
  GTypeInterface parent;

  PGMarkerStyle (*get_marker_style)(PGDataset *dataset);
  gboolean (*iter_init)(PGDataset *dataset, PGDatasetIter *iter);
  gboolean (*iter_next)(PGDataset *dataset, PGDatasetIter *iter);
  gboolean (*iter_prev)(PGDataset *dataset, PGDatasetIter *iter);
  gboolean (*get)(PGDataset *dataset, PGDatasetIter *iter, gdouble *x,
                  gdouble *y, gdouble *ystddev);
  gboolean (*get_extrema)(PGDataset *dataset, gdouble *xmin, gdouble *xmax,
                          gdouble *ymin, gdouble *ymax);
  gboolean (*get_log_extrema)(PGDataset *dataset, gdouble *xmin, gdouble *xmax,
                              gdouble *ymin, gdouble *ymax);
  void (*get_color)(PGDataset *dataset, GdkRGBA *color);
  void (*get_marker_line_color)(PGDataset *dataset, GdkRGBA *color);
  gboolean (*get_marker_fill)(PGDataset *dataset);
  void (*get_marker_fill_color)(PGDataset *self, GdkRGBA *color);
  void (*get_marker_line_width)(PGDataset *self, double *width);
  void (*get_line_width)(PGDataset *self, double *width);
  void (*get_marker_size)(PGDataset *self, double *size);
  int (*get_length)(PGDataset *dataset);
  gboolean (*has_valid_standard_deviation)(PGDataset *dataset);
  gboolean (*is_interpolation_enabled)(PGDataset *dataset);
};

PGMarkerStyle pg_dataset_get_marker_style(PGDataset *self);

gboolean pg_dataset_get_extrema(PGDataset *self, gdouble *xmin, gdouble *xmax,
                                gdouble *ymin, gdouble *ymax);

gboolean pg_dataset_get_log_extrema(PGDataset *dataset, gdouble *xmin,
                                    gdouble *xmax, gdouble *ymin,
                                    gdouble *ymax);

void pg_dataset_get_color(PGDataset *self, GdkRGBA *color);

void pg_dataset_get_marker_line_color(PGDataset *self, GdkRGBA *color);

void pg_dataset_get_marker_fill_color(PGDataset *self, GdkRGBA *color);

void pg_dataset_get_marker_line_width(PGDataset *self, double *width);

void pg_dataset_get_line_width(PGDataset *self, double *width);

void pg_dataset_get_marker_size(PGDataset *self, double *size);

gboolean pg_dataset_get_marker_fill(PGDataset *self);

gboolean pg_dataset_get_iter_first(PGDataset *self, PGDatasetIter *iter);

gboolean pg_dataset_iter_next(PGDataset *self, PGDatasetIter *iter);

gboolean pg_dataset_iter_prev(PGDataset *self, PGDatasetIter *iter);

gboolean pg_dataset_get(PGDataset *self, PGDatasetIter *iter, gdouble *x,
                        gdouble *y, gdouble *ystddev);

gboolean pg_dataset_interpolate(PGDataset *self);

gboolean pg_dataset_has_valid_standard_deviation(PGDataset *self);

int pg_dataset_get_length(PGDataset *self);

G_END_DECLS

#endif  // SRC_PG_DATASET_H_
