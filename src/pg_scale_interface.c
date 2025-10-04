#include "pg_scale_interface.h"

G_DEFINE_INTERFACE(PGScale, pg_scale, G_TYPE_OBJECT);

static void pg_scale_default_init(PGScaleInterface *iface) {
  iface->draw = NULL;
  iface->render = NULL;
  iface->is_auto_range = NULL;
  iface->set_range_auto = NULL;
  iface->set_range = NULL;
  iface->update_range = NULL;
  iface->get_range = NULL;
  iface->get_position = NULL;
  iface->set_position = NULL;
  iface->get_orientation = NULL;
  iface->set_orientation = NULL;
}

void pg_scale_draw(PGScale *self, cairo_t *cr, gint left, gint right, gint top,
                   gint bottom) {
  PGScaleInterface *iface;

  iface = PG_SCALE_GET_IFACE(self);
  if (iface->draw) {
    iface->draw(self, cr, left, right, top, bottom);
  } else {
    g_error("Missing draw handler for PGScaleInterface!");
  }
}

void pg_scale_render(PGScale *self) {
  PGScaleInterface *iface;

  iface = PG_SCALE_GET_IFACE(self);
  if (iface->render) {
    iface->render(self);
  }
}

void pg_scale_get_range(PGScale *self, gdouble *min, gdouble *max) {
  PGScaleInterface *iface;

  iface = PG_SCALE_GET_IFACE(self);
  if (iface->get_range) {
    iface->get_range(self, min, max);
  } else {
    *min = -1.;
    *max = 1.;
  }
}

void pg_scale_set_range_auto(PGScale *self) {
  PGScaleInterface *iface;

  iface = PG_SCALE_GET_IFACE(self);
  if (iface->set_range_auto) {
    iface->set_range_auto(self);
  }
}

void pg_scale_set_range(PGScale *self, gdouble min, gdouble max) {
  PGScaleInterface *iface;

  iface = PG_SCALE_GET_IFACE(self);
  if (iface->set_range) {
    iface->set_range(self, min, max);
  }
}

void pg_scale_update_range(PGScale *self, gdouble min, gdouble max) {
  PGScaleInterface *iface;

  iface = PG_SCALE_GET_IFACE(self);
  if (iface->update_range) {
    iface->update_range(self, min, max);
  }
}

gboolean pg_scale_is_auto_range(PGScale *self) {
  PGScaleInterface *iface;

  iface = PG_SCALE_GET_IFACE(self);
  if (iface->is_auto_range) {
    return iface->is_auto_range(self);
  }
  return FALSE;
}

void pg_scale_grid_show(PGScale *self, gboolean show) {
  PGScaleInterface *iface;

  iface = PG_SCALE_GET_IFACE(self);
  if (iface->show_grid) {
    iface->show_grid(self, show);
  }
}

void pg_scale_set_position(PGScale *self, PGPosition position) {
  PGScaleInterface *iface = PG_SCALE_GET_IFACE(self);
  if (iface->set_position) {
    iface->set_position(self, position);
  }
}
void pg_scale_set_orientation(PGScale *self, PGOrientation orientation) {
  PGScaleInterface *iface = PG_SCALE_GET_IFACE(self);
  if (iface->set_orientation) {
    iface->set_orientation(self, orientation);
  }
}
PGPosition pg_scale_get_position(PGScale *self) {
  PGScaleInterface *iface = PG_SCALE_GET_IFACE(self);
  if (iface->get_position) {
    return iface->get_position(self);
  }
  return PG_POSITION_INVALID;
}
PGOrientation pg_scale_get_orientation(PGScale *self) {
  PGScaleInterface *iface = PG_SCALE_GET_IFACE(self);
  if (iface->get_orientation) {
    return iface->get_orientation(self);
  }
  return PG_ORIENTATION_INVALID;
}
