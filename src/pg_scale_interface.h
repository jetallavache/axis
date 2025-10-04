#ifndef SRC_PG_SCALE_INTERFACE_H_
#define SRC_PG_SCALE_INTERFACE_H_

#include <gtk/gtk.h>

#include "pg_enum.h"

G_BEGIN_DECLS

#define PG_TYPE_SCALE (pg_scale_get_type())

G_DECLARE_INTERFACE(PGScale, pg_scale, PG, SCALE, GObject)

struct _PGScaleInterface {
  GTypeInterface parent_iface;
  void (*draw)(PGScale *self, cairo_t *cr, gint left, gint right, gint top,
               gint bottom);
  void (*render)(PGScale *self);
  void (*get_range)(PGScale *self, gdouble *min, gdouble *max);
  void (*set_range)(PGScale *self, gdouble min, gdouble max);
  void (*update_range)(PGScale *self, gdouble min, gdouble max);
  void (*set_range_auto)(PGScale *self);
  void (*set_auto_range)(PGScale *self);
  gboolean (*is_auto_range)(PGScale *scale);
  void (*show_grid)(PGScale *scale, gboolean show);
  PGPosition (*get_position)(PGScale *scale);
  PGOrientation (*get_orientation)(PGScale *scale);
  void (*set_position)(PGScale *scale, PGPosition position);
  void (*set_orientation)(PGScale *scale, PGOrientation orientation);
};

void pg_scale_render(PGScale *self);

void pg_scale_draw(PGScale *self, cairo_t *cr, gint left, gint right, gint top,
                   gint bottom);

void pg_scale_get_range(PGScale *scale, gdouble *min, gdouble *max);

void pg_scale_set_range_auto(PGScale *scale);

void pg_scale_set_range(PGScale *scale, gdouble min, gdouble max);

void pg_scale_update_range(PGScale *scale, gdouble min, gdouble max);

gboolean pg_scale_is_auto_range(PGScale *scale);

void pg_scale_grid_show(PGScale *scale, gboolean show);

void pg_scale_set_position(PGScale *scale, PGPosition position);

void pg_scale_set_orientation(PGScale *scale, PGOrientation orientation);

PGPosition pg_scale_get_position(PGScale *scale);

PGOrientation pg_scale_get_orientation(PGScale *scale);

G_END_DECLS

#endif  // SRC_PG_SCALE_INTERFACE_H_
