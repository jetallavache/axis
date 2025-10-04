#ifndef SRC_PG_DATASET_SIMPLE_H_
#define SRC_PG_DATASET_SIMPLE_H_

#include <gdk/gdk.h>
#include <glib-object.h>

#include "pg_dataset_interface.h"
#include "pg_enum.h"

G_BEGIN_DECLS

#define PG_TYPE_DATASET_SIMPLE (pg_dataset_simple_get_type())
#define PG_DATASET_SIMPLE(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST((obj), PG_TYPE_DATASET_SIMPLE, PGDatasetSimple))
#define PG_DATASET_SIMPLE_CONST(obj)                         \
  (G_TYPE_CHECK_INSTANCE_CAST((obj), PG_TYPE_DATASET_SIMPLE, \
                              PGDatasetSimple const))
#define PG_DATASET_SIMPLE_CLASS(klass)                      \
  (G_TYPE_CHECK_CLASS_CAST((klass), PG_TYPE_DATASET_SIMPLE, \
                           PGDatasetSimpleClass))
#define PG_IS_DATASET_SIMPLE(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE((obj), PG_TYPE_DATASET_SIMPLE))
#define PG_IS_DATASET_SIMPLE_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE((klass), PG_TYPE_DATASET_SIMPLE))
#define PG_DATASET_SIMPLE_GET_CLASS(obj)                    \
  (G_TYPE_INSTANCE_GET_CLASS((obj), PG_TYPE_DATASET_SIMPLE, \
                             PGDatasetSimpleClass))

typedef struct _PGDatasetSimple PGDatasetSimple;
typedef struct _PGDatasetSimpleClass PGDatasetSimpleClass;
typedef struct _PGDatasetSimplePrivate PGDatasetSimplePrivate;

struct _PGDatasetSimple {
  GObject parent;
  PGDatasetSimplePrivate *priv;
};

struct _PGDatasetSimpleClass {
  GObjectClass parent_class;
};

typedef struct _PGTriple PGTriple;

struct _PGTriple {
  gdouble x, y, ystddev;
};

GType pg_dataset_simple_get_type(void) G_GNUC_CONST;

PGDatasetSimple *pg_dataset_simple_new(GList *list, gboolean valid_stddev,
                                       gboolean interpolate);

gint pg_dataset_simple_get_length(PGDatasetSimple *dataset);

void pg_dataset_simple_set_style(PGDatasetSimple *dataset, PGMarkerStyle oxq);

void pg_dataset_simple_append(PGDatasetSimple *dataset, gdouble x, gdouble y,
                              gdouble ystddev);

void pg_dataset_simple_set_color(PGDatasetSimple *dataset, GdkRGBA *color);

void pg_dataset_simple_set_marker_line_color(PGDatasetSimple *self,
                                             GdkRGBA *color);

void pg_dataset_simple_set_marker_fill_color(PGDatasetSimple *self,
                                             GdkRGBA *color);

void pg_dataset_simple_set_marker_line_width(PGDatasetSimple *self,
                                             double width);

void pg_dataset_simple_set_line_width(PGDatasetSimple *self, double width);

void pg_dataset_simple_set_marker_size(PGDatasetSimple *self, double size);

void pg_dataset_simple_set_marker_fill(PGDatasetSimple *self,
                                       gboolean marker_fill);

G_END_DECLS

#endif  // SRC_PG_DATASET_SIMPLE_H_
