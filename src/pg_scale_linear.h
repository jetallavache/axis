#ifndef SRC_PG_SCALE_LINEAR_H_
#define SRC_PG_SCALE_LINEAR_H_

#include <gtk/gtk.h>

#include "pg_enum.h"
#include "pg_scale_interface.h"

G_BEGIN_DECLS

#define PG_TYPE_SCALE_LINEAR (pg_scale_linear_get_type())
#define PG_SCALE_LINEAR(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST((obj), PG_TYPE_SCALE_LINEAR, PGScaleLinear))
#define PG_SCALE_LINEAR_CONST(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST((obj), PG_TYPE_SCALE_LINEAR, PGScaleLinear const))
#define PG_SCALE_LINEAR_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST((klass), PG_TYPE_SCALE_LINEAR, PGScaleLinearClass))
#define PG_IS_SCALE_LINEAR(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE((obj), PG_TYPE_SCALE_LINEAR))
#define PG_IS_SCALE_LINEAR_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE((klass), PG_TYPE_SCALE_LINEAR))
#define PG_SCALE_LINEAR_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS((obj), PG_TYPE_SCALE_LINEAR, PGScaleLinearClass))

typedef struct _PGScaleLinear PGScaleLinear;
typedef struct _PGScaleLinearClass PGScaleLinearClass;
typedef struct _PGScaleLinearPrivate PGScaleLinearPrivate;

struct _PGScaleLinear {
  GObject parent;

  PGScaleLinearPrivate *priv;
};

struct _PGScaleLinearClass {
  GObjectClass parent_class;
};

GType pg_scale_linear_get_type(void) G_GNUC_CONST;
PGScaleLinear *pg_scale_linear_new(PGPosition position,
                                   PGOrientation orientation);

void pg_scale_linear_set_ticks(PGScaleLinear *scale, gdouble major_step,
                               gint minors_per_major);
void pg_scale_linear_set_label(PGScaleLinear *plot, gchar *label);
void pg_scale_linear_set_position(PGScaleLinear *scale, PGPosition position);
void pg_scale_linear_set_orientation(PGScaleLinear *scale,
                                     PGOrientation orientation);
PGPosition pg_scale_linear_get_position(PGScaleLinear *scale);
PGOrientation pg_scale_linear_get_orientation(PGScaleLinear *scale);

G_END_DECLS

#endif  // SRC_PG_SCALE_LINEAR_H_
