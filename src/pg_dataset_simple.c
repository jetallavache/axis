#include "pg_dataset_simple.h"

#include <gtk/gtk.h>
#include <math.h>

#include "pg_dataset_interface.h"

static void update_extrema_cache(PGDatasetSimple *dataset);

struct _PGDatasetSimplePrivate {
  GList *list;
  gint count;
  double x_min;
  double y_min;
  double x_max;
  double y_max;
  double x_log_min;
  double y_log_min;
  GdkRGBA color;
  GdkRGBA marker_line_color;
  GdkRGBA marker_fill_color;
  double line_width;
  double marker_line_width;
  double marker_size;
  gboolean marker_fill;

  PGMarkerStyle style;

  gboolean interpolation_enabled;
  gboolean valid_stddev;
};

static void pg_dataset_simple_interface_init(PGDatasetInterface *iface);

G_DEFINE_TYPE_WITH_CODE(PGDatasetSimple, pg_dataset_simple, G_TYPE_OBJECT,
                        G_IMPLEMENT_INTERFACE(PG_TYPE_DATASET,
                                              pg_dataset_simple_interface_init)
                            G_ADD_PRIVATE(PGDatasetSimple));

static void pg_dataset_simple_finalize(GObject *object) {
  G_OBJECT_CLASS(pg_dataset_simple_parent_class)->finalize(object);
}

enum {
  PROP_0,

  PROP_LIST,
  PROP_COUNT,
  PROP_VALID_STDDEV,
  PROP_INTERPOLATION_ENABLED,

  N_PROPERTIES
};

static GParamSpec *obj_properties[N_PROPERTIES] = {
    NULL,
};

static void pg_dataset_simple_set_gproperty(GObject *object, guint prop_id,
                                            const GValue *value,
                                            GParamSpec *spec) {
  PGDatasetSimple *self = PG_DATASET_SIMPLE(object);
  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);

  switch (prop_id) {
    case PROP_INTERPOLATION_ENABLED:
      priv->interpolation_enabled = g_value_get_boolean(value);
      break;
    case PROP_VALID_STDDEV:
      priv->valid_stddev = g_value_get_boolean(value);
      break;
    case PROP_COUNT:
      priv->count = g_value_get_int(value);
      break;
    case PROP_LIST:
      g_list_free_full(priv->list, g_free);
      priv->list = g_value_get_pointer(value);
      update_extrema_cache(self);
      break;
    default:
      G_OBJECT_WARN_INVALID_PROPERTY_ID(self, prop_id, spec);
  }
}

static void pg_dataset_simple_get_gproperty(GObject *object, guint prop_id,
                                            GValue *value, GParamSpec *spec) {
  PGDatasetSimple *self = PG_DATASET_SIMPLE(object);
  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);

  switch (prop_id) {
    case PROP_INTERPOLATION_ENABLED:
      g_value_set_boolean(value, priv->interpolation_enabled);
      break;
    case PROP_VALID_STDDEV:
      g_value_set_boolean(value, priv->valid_stddev);
      break;
    case PROP_COUNT:
      g_value_set_int(value, priv->count);
      break;
    case PROP_LIST:
      g_value_set_pointer(value, priv->list);
      break;
    default:
      G_OBJECT_WARN_INVALID_PROPERTY_ID(self, prop_id, spec);
  }
}

static void pg_dataset_simple_class_init(PGDatasetSimpleClass *klass) {
  GObjectClass *object_class = G_OBJECT_CLASS(klass);

  object_class->finalize = pg_dataset_simple_finalize;

  object_class->set_property = pg_dataset_simple_set_gproperty;
  object_class->get_property = pg_dataset_simple_get_gproperty;

  obj_properties[PROP_LIST] =
      g_param_spec_pointer("list", "PGDataset::list", "the store data",
                           G_PARAM_CONSTRUCT_ONLY | G_PARAM_READWRITE);

  obj_properties[PROP_COUNT] =
      g_param_spec_int("count", "PGDataset::count", "count of datapoints", -1,
                       10000, -1, G_PARAM_READABLE);

  obj_properties[PROP_VALID_STDDEV] = g_param_spec_boolean(
      "valid_stddev", "PGDataset::valid_stddev",
      "is the stdandard deviation associated to this datatset valid", FALSE,
      G_PARAM_READWRITE);

  obj_properties[PROP_INTERPOLATION_ENABLED] = g_param_spec_boolean(
      "interpolation_enabled", "PGDataset::interpolation_enabled",
      "shall the points be interpolated", FALSE, G_PARAM_READWRITE);

  g_object_class_install_properties(object_class, N_PROPERTIES, obj_properties);
}

static void pg_dataset_simple_init(PGDatasetSimple *self) {
  PGDatasetSimplePrivate *priv = self->priv =
      pg_dataset_simple_get_instance_private(self);
  priv->list = NULL;
  priv->count = -1;
  priv->x_min = +G_MAXDOUBLE;
  priv->y_min = +G_MAXDOUBLE;
  priv->x_log_min = +G_MAXDOUBLE;
  priv->y_log_min = +G_MAXDOUBLE;
  priv->x_max = -G_MAXDOUBLE;
  priv->y_max = -G_MAXDOUBLE;
  gdk_rgba_parse(&priv->color, "blue");
  gdk_rgba_parse(&priv->marker_line_color, "blue");
  gdk_rgba_parse(&priv->marker_fill_color, "blue");
  priv->line_width = 1.5;
  priv->marker_line_width = 1.5;
  priv->marker_size = 8.0;
  priv->marker_fill = 0;
  priv->style = PG_MARKER_STYLE_SQUARE;
}

PGDatasetSimple *pg_dataset_simple_new(GList *list, gboolean valid_stddev,
                                       gboolean interpolate) {
  return g_object_new(PG_TYPE_DATASET_SIMPLE, "valid_stddev", valid_stddev,
                      "interpolation_enabled", interpolate, "list", list, NULL);
}

void pg_dataset_simple_set_style(PGDatasetSimple *self, PGMarkerStyle oxq) {
  g_return_if_fail(self);
  g_return_if_fail(PG_IS_DATASET_SIMPLE(self));
  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);
  priv->style = oxq;
}

static void update_extrema_cache(PGDatasetSimple *self) {
  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);

  PGDatasetIter iter;
  double x, y, ystddev;
  double x_min, y_min, x_log_min, y_log_min;
  double x_max, y_max;
  double y_upper;
  double y_lower;
  const gboolean valid_stddev =
      pg_dataset_has_valid_standard_deviation(PG_DATASET(self));

  x_log_min = x_min = +G_MAXDOUBLE;
  y_log_min = y_min = +G_MAXDOUBLE;
  x_max = -G_MAXDOUBLE;
  y_max = -G_MAXDOUBLE;

  if (pg_dataset_get_iter_first(PG_DATASET(self), &iter)) {
    pg_dataset_get(PG_DATASET(self), &iter, &x, &y, &ystddev);
    x_min = x_max = x;
    y_min = y_max = y;

    if (x > 0.) x_log_min = x;
    if (y > 0.) y_log_min = y;

    if (valid_stddev) {
      y_min -= ystddev;
      y_max += ystddev;
    }
    while (pg_dataset_iter_next(PG_DATASET(self), &iter)) {
      pg_dataset_get(PG_DATASET(self), &iter, &x, &y, &ystddev);
      if (x < x_min) {
        x_min = x;
      }
      if (x > x_max) {
        x_max = x;
      }
      if (x < x_log_min && x > 0.) {
        x_log_min = x;
      }
      y_upper = y_lower = y;
      if (valid_stddev) {
        g_assert(ystddev >= 0.);
        y_upper += ystddev;
        y_lower -= ystddev;
      }
      if (y_lower < y_min) {
        y_min = y_lower;
      }
      if (y_upper > y_max) {
        y_max = y_upper;
      }
      if (y < y_log_min && y > 0.) {
        y_log_min = y;
      }
    }
  }

  priv->x_min = x_min;
  priv->y_min = y_min;
  priv->x_max = x_max;
  priv->y_max = y_max;
  priv->x_log_min = x_log_min;
  priv->y_log_min = y_log_min;
}

void pg_dataset_simple_append(PGDatasetSimple *self, gdouble x, gdouble y,
                              gdouble ystddev) {
  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);

  PGTriple *pair = g_new0(PGTriple, 1);
  pair->x = x;
  pair->y = y;
  if (ystddev < 0.) {
    g_warning("pg_dataset_simple_append: ystddev has to be positive");
    ystddev = fabs(ystddev);
  }
  pair->ystddev = ystddev;
  if (priv->count < 0) {
    priv->count = g_list_length(priv->list);
  }
  priv->count++;
  if (priv->x_min > x) priv->x_min = x;
  if (priv->x_max < x) priv->x_max = x;
  if (priv->x_log_min > x && x > 0.) priv->x_log_min = x;

  const gboolean valid_stddev =
      pg_dataset_has_valid_standard_deviation(PG_DATASET(self));
  double y_lower = y;
  double y_upper = y;
  if (valid_stddev) {
    g_assert(ystddev >= 0.);
    y_upper += ystddev;
    y_lower -= ystddev;
  }
  if (priv->y_min > y_lower) priv->y_min = y_lower;
  if (priv->y_max < y_upper) priv->y_max = y_upper;
  if (priv->y_log_min > y_lower && y_lower > 0.) priv->y_log_min = y_lower;

  priv->list = g_list_append(priv->list, pair);
}

void pg_dataset_simple_clear(PGDatasetSimple *self) {
  g_object_set(self, "list", NULL, NULL);
}

void pg_dataset_simple_set_color(PGDatasetSimple *self, GdkRGBA *color) {
  g_return_if_fail(self);
  g_return_if_fail(color);

  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);

  priv->color = *color;
}

void pg_dataset_simple_set_marker_line_color(PGDatasetSimple *self,
                                             GdkRGBA *color) {
  g_return_if_fail(self);
  g_return_if_fail(color);

  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);

  priv->marker_line_color = *color;
}

void pg_dataset_simple_set_marker_fill_color(PGDatasetSimple *self,
                                             GdkRGBA *color) {
  g_return_if_fail(self);
  g_return_if_fail(color);

  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);

  priv->marker_fill_color = *color;
  priv->marker_fill = TRUE;
}

void pg_dataset_simple_set_marker_line_width(PGDatasetSimple *self,
                                             double width) {
  g_return_if_fail(self);

  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);

  priv->marker_line_width = width;
}

void pg_dataset_simple_set_line_width(PGDatasetSimple *self, double width) {
  g_return_if_fail(self);

  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);

  priv->line_width = width;
}

void pg_dataset_simple_set_marker_size(PGDatasetSimple *self, double size) {
  g_return_if_fail(self);

  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);

  priv->marker_size = size;
}

void pg_dataset_simple_set_marker_fill(PGDatasetSimple *self,
                                       gboolean marker_fill) {
  g_return_if_fail(self);

  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);

  priv->marker_fill = marker_fill;
}

static void get_color(PGDataset *dataset, GdkRGBA *color) {
  g_return_if_fail(dataset);
  g_return_if_fail(color);

  PGDatasetSimple *self = PG_DATASET_SIMPLE(dataset);
  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);

  *color = priv->color;
}

static void get_marker_line_color(PGDataset *dataset, GdkRGBA *color) {
  g_return_if_fail(dataset);
  g_return_if_fail(color);

  PGDatasetSimple *self = PG_DATASET_SIMPLE(dataset);
  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);

  *color = priv->marker_line_color;
}

static void get_marker_fill_color(PGDataset *dataset, GdkRGBA *color) {
  g_return_if_fail(dataset);
  g_return_if_fail(color);

  PGDatasetSimple *self = PG_DATASET_SIMPLE(dataset);
  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);

  *color = priv->marker_fill_color;
}

static void get_marker_line_width(PGDataset *dataset, double *width) {
  g_return_if_fail(dataset);
  g_return_if_fail(width);

  PGDatasetSimple *self = PG_DATASET_SIMPLE(dataset);
  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);

  *width = priv->marker_line_width;
}

static void get_line_width(PGDataset *dataset, double *width) {
  g_return_if_fail(dataset);
  g_return_if_fail(width);

  PGDatasetSimple *self = PG_DATASET_SIMPLE(dataset);
  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);

  *width = priv->line_width;
}

static void get_marker_size(PGDataset *dataset, double *size) {
  g_return_if_fail(dataset);
  g_return_if_fail(size);

  PGDatasetSimple *self = PG_DATASET_SIMPLE(dataset);
  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);

  *size = priv->marker_size;
}

static gboolean get_marker_fill(PGDataset *dataset) {
  if (!dataset) return FALSE;

  PGDatasetSimple *self = PG_DATASET_SIMPLE(dataset);
  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);

  return priv->marker_fill;
}

static gboolean get_extrema(PGDataset *dataset, gdouble *xmin, gdouble *xmax,
                            gdouble *ymin, gdouble *ymax) {
  PGDatasetSimple *self = PG_DATASET_SIMPLE(dataset);
  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);

  if (priv->list != NULL) {
    if (xmin) *xmin = priv->x_min;
    if (xmax) *xmax = priv->x_max;
    if (ymin) *ymin = priv->y_min;
    if (ymax) *ymax = priv->y_max;
    return TRUE;
  }
  priv->list = NULL;
  priv->count = -1;
  priv->x_min = +G_MAXDOUBLE;
  priv->y_min = +G_MAXDOUBLE;
  priv->x_max = -G_MAXDOUBLE;
  priv->y_max = -G_MAXDOUBLE;
  return FALSE;
}

static gboolean get_log_extrema(PGDataset *dataset, gdouble *xmin,
                                gdouble *xmax, gdouble *ymin, gdouble *ymax) {
  PGDatasetSimple *self = PG_DATASET_SIMPLE(dataset);
  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);

  if (priv->list != NULL) {
    if (xmin) *xmin = priv->x_log_min;
    if (xmax) *xmax = priv->x_max;
    if (ymin) *ymin = priv->y_log_min;
    if (ymax) *ymax = priv->y_max;
    return TRUE;
  }

  priv->list = NULL;
  priv->count = -1;
  priv->x_log_min = +G_MAXDOUBLE;
  priv->y_log_min = +G_MAXDOUBLE;
  priv->x_max = -G_MAXDOUBLE;
  priv->y_max = -G_MAXDOUBLE;
  return FALSE;
}

gboolean iter_init(PGDataset *dataset, PGDatasetIter *iter) {
  g_return_val_if_fail(dataset, FALSE);
  g_return_val_if_fail(PG_IS_DATASET_SIMPLE(dataset), FALSE);
  g_return_val_if_fail(iter, FALSE);
  PGDatasetSimple *self = PG_DATASET_SIMPLE(dataset);
  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);
  iter->dataset = dataset;
  iter->state = priv->list;
  return (iter->state != NULL);
}

static gboolean iter_next(PGDataset *dataset, PGDatasetIter *iter) {
  g_return_val_if_fail(iter, FALSE);
  g_return_val_if_fail(iter->state, FALSE);
  g_return_val_if_fail(dataset == iter->dataset, FALSE);
  iter->state = ((GList *)(iter->state))->next;
  return (iter->state != NULL);
}

static gboolean iter_prev(PGDataset *dataset, PGDatasetIter *iter) {
  g_return_val_if_fail(iter, FALSE);
  g_return_val_if_fail(iter->state, FALSE);
  g_return_val_if_fail(dataset == iter->dataset, FALSE);
  iter->state = ((GList *)(iter->state))->prev;
  return (iter->state != NULL);
}

static gboolean get(PGDataset *dataset, PGDatasetIter *iter, gdouble *x,
                    gdouble *y, gdouble *ystddev) {
  g_return_val_if_fail(iter, FALSE);
  g_return_val_if_fail(iter->state, FALSE);
  g_return_val_if_fail(dataset == iter->dataset, FALSE);
  PGTriple *pair = ((GList *)(iter->state))->data;
  if (G_LIKELY(pair)) {
    if (G_LIKELY(x)) *((double *)x) = pair->x;
    if (G_LIKELY(y)) *((double *)y) = pair->y;
    if (G_LIKELY(ystddev)) *((double *)ystddev) = pair->ystddev;
    return TRUE;
  }
  return FALSE;
}

static PGMarkerStyle get_marker_style(PGDataset *dataset) {
  PGDatasetSimple *self = PG_DATASET_SIMPLE(dataset);
  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);
  return priv->style;
}

static gboolean has_valid_standard_deviation(PGDataset *dataset) {
  g_return_val_if_fail(PG_IS_DATASET_SIMPLE(dataset), FALSE);
  return PG_DATASET_SIMPLE(dataset)->priv->valid_stddev;
}

static gboolean is_interpolation_enabled(PGDataset *dataset) {
  g_return_val_if_fail(PG_IS_DATASET_SIMPLE(dataset), FALSE);
  return PG_DATASET_SIMPLE(dataset)->priv->interpolation_enabled;
}

gint get_length(PGDataset *dataset) {
  g_return_val_if_fail(PG_IS_DATASET_SIMPLE(dataset), FALSE);
  PGDatasetSimple *self = PG_DATASET_SIMPLE(dataset);
  PGDatasetSimplePrivate *priv = pg_dataset_simple_get_instance_private(self);
  if (priv->count >= 0) return priv->count;
  return priv->count = (gint)g_list_length(priv->list);
}

static void pg_dataset_simple_interface_init(PGDatasetInterface *iface) {
  iface->get_color = get_color;
  iface->get_marker_line_color = get_marker_line_color;
  iface->get_marker_fill_color = get_marker_fill_color;
  iface->get_marker_line_width = get_marker_line_width;
  iface->get_line_width = get_line_width;
  iface->get_marker_size = get_marker_size;
  iface->get_extrema = get_extrema;
  iface->get_log_extrema = get_log_extrema;
  iface->is_interpolation_enabled = is_interpolation_enabled;
  iface->has_valid_standard_deviation = has_valid_standard_deviation;
  iface->iter_init = iter_init;
  iface->iter_next = iter_next;
  iface->iter_prev = iter_prev;
  iface->get_marker_style = get_marker_style;
  iface->get = get;
  iface->get_marker_fill = get_marker_fill;
  iface->get_length = get_length;
}
