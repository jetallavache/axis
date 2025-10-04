#ifndef SRC_PG_SCALE_LOG_H_
#define SRC_PG_SCALE_LOG_H_

#include <gtk/gtk.h>

#include "pg_enum.h"
#include "pg_scale_interface.h"

G_BEGIN_DECLS

#define PG_TYPE_SCALE_LOG (pg_scale_log_get_type())
#define PG_SCALE_LOG(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST((obj), PG_TYPE_SCALE_LOG, PGScaleLog))
#define PG_SCALE_LOG_CONST(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST((obj), PG_TYPE_SCALE_LOG, PGScaleLog const))
#define PG_SCALE_LOG_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST((klass), PG_TYPE_SCALE_LOG, PGScaleLogClass))
#define PG_IS_SCALE_LOG(obj) \
  (G_TYPE_CHECK_INSTANCE_TYPE((obj), PG_TYPE_SCALE_LOG))
#define PG_IS_SCALE_LOG_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_TYPE((klass), PG_TYPE_SCALE_LOG))
#define PG_SCALE_LOG_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS((obj), PG_TYPE_SCALE_LOG, PGScaleLogClass))

typedef struct _PGScaleLog PGScaleLog;
typedef struct _PGScaleLogClass PGScaleLogClass;
typedef struct _PGScaleLogPrivate PGScaleLogPrivate;

struct _PGScaleLog {
  GObject parent;

  PGScaleLogPrivate *priv;
};

struct _PGScaleLogClass {
  GObjectClass parent_class;
};

GType pg_scale_log_get_type(void) G_GNUC_CONST;
PGScaleLog *pg_scale_log_new(PGPosition position, PGOrientation orientation);

void pg_scale_log_set_ticks(PGScaleLog *scale, gdouble major_step,
                            gint minors_per_major);
void pg_scale_log_set_label(PGScaleLog *plot, gchar *label);
gdouble pg_scale_log_get_major_delta(PGScaleLog *scale);
G_END_DECLS

#endif  // SRC_PG_SCALE_LOG_H_
