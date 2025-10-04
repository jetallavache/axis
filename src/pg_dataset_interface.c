#include "pg_dataset_interface.h"

G_DEFINE_INTERFACE(PGDataset, pg_dataset, G_TYPE_OBJECT)

PGMarkerStyle pg_dataset_get_marker_style(PGDataset *self) {
  PGDatasetInterface *iface;

  iface = PG_DATASET_GET_IFACE(self);
  if (iface->get_marker_style) {
    return iface->get_marker_style(self);
  }
  return PG_MARKER_STYLE_INVALID;
}

void pg_dataset_get_color(PGDataset *self, GdkRGBA *rgba) {
  PGDatasetInterface *iface;

  iface = PG_DATASET_GET_IFACE(self);
  if (iface->get_color) {
    iface->get_color(self, rgba);
  } else {
    gdk_rgba_parse(rgba, "red");
  }
}

int pg_dataset_get_length(PGDataset *self) {
  PGDatasetInterface *iface;

  iface = PG_DATASET_GET_IFACE(self);
  if (iface->get_length) {
    return iface->get_length(self);
  } else {
    return 0;
  }
}

gboolean pg_dataset_get_marker_fill(PGDataset *self) {
  PGDatasetInterface *iface;

  iface = PG_DATASET_GET_IFACE(self);
  if (iface->get_marker_fill) {
    return iface->get_marker_fill(self);
  } else {
    return FALSE;
  }
}

void pg_dataset_get_marker_line_color(PGDataset *self, GdkRGBA *rgba) {
  PGDatasetInterface *iface;

  iface = PG_DATASET_GET_IFACE(self);
  if (iface->get_marker_line_color) {
    iface->get_marker_line_color(self, rgba);
  } else {
    gdk_rgba_parse(rgba, "red");
  }
}

void pg_dataset_get_marker_fill_color(PGDataset *self, GdkRGBA *rgba) {
  PGDatasetInterface *iface;

  iface = PG_DATASET_GET_IFACE(self);
  if (iface->get_marker_fill_color) {
    iface->get_marker_fill_color(self, rgba);
  } else {
    gdk_rgba_parse(rgba, "red");
  }
}

void pg_dataset_get_marker_line_width(PGDataset *self, double *width) {
  PGDatasetInterface *iface;

  iface = PG_DATASET_GET_IFACE(self);
  if (iface->get_marker_line_width) {
    iface->get_marker_line_width(self, width);
  } else {
    *width = 1.5;
  }
}

void pg_dataset_get_line_width(PGDataset *self, double *width) {
  PGDatasetInterface *iface;

  iface = PG_DATASET_GET_IFACE(self);
  if (iface->get_line_width) {
    iface->get_line_width(self, width);
  } else {
    *width = 1.5;
  }
}

void pg_dataset_get_marker_size(PGDataset *self, double *size) {
  PGDatasetInterface *iface;

  iface = PG_DATASET_GET_IFACE(self);
  if (iface->get_marker_size) {
    iface->get_marker_size(self, size);
  } else {
    *size = 8.;
  }
}

gboolean pg_dataset_get_iter_first(PGDataset *self, PGDatasetIter *iter) {
  PGDatasetInterface *iface;

  iface = PG_DATASET_GET_IFACE(self);
  if (iface->iter_init) {
    return iface->iter_init(self, iter);
  } else {
    g_error(
        "Implementing the `iter_init` interface for PGDataset is necessary!");
  }
  return FALSE;
}

gboolean pg_dataset_iter_next(PGDataset *self, PGDatasetIter *iter) {
  PGDatasetInterface *iface;

  iface = PG_DATASET_GET_IFACE(self);
  if (iface->iter_next) {
    return iface->iter_next(self, iter);
  } else {
    g_error(
        "Implementing the `iter_next` interface for PGDataset is necessary!");
  }
  return FALSE;
}

gboolean pg_dataset_iter_prev(PGDataset *self, PGDatasetIter *iter) {
  PGDatasetInterface *iface;

  iface = PG_DATASET_GET_IFACE(self);
  if (iface->iter_prev) {
    return iface->iter_prev(self, iter);
  } else {
    g_error(
        "Implementing the `iter_prev` interface for PGDataset is necessary!");
  }
  return FALSE;
}

gboolean pg_dataset_get(PGDataset *self, PGDatasetIter *iter, gdouble *x,
                        gdouble *y, gdouble *ystddev) {
  PGDatasetInterface *iface;

  iface = PG_DATASET_GET_IFACE(self);
  if (iface->get) {
    return iface->get(self, iter, x, y, ystddev);
  } else {
    g_error("Implementing the `get` interface for PGDataset is necessary!");
  }
  return FALSE;
}

gboolean pg_dataset_get_extrema(PGDataset *self, gdouble *xmin, gdouble *xmax,
                                gdouble *ymin, gdouble *ymax) {
  PGDatasetInterface *iface;

  iface = PG_DATASET_GET_IFACE(self);
  if (iface->get_extrema) {
    return iface->get_extrema(self, xmin, xmax, ymin, ymax);
  } else {
    g_error("Implementing the `get` interface for PGDataset is necessary!");
  }
  return FALSE;
}

gboolean pg_dataset_get_log_extrema(PGDataset *dataset, gdouble *xmin,
                                    gdouble *xmax, gdouble *ymin,
                                    gdouble *ymax) {
  PGDatasetInterface *iface;

  iface = PG_DATASET_GET_IFACE(dataset);
  if (iface->get_log_extrema) {
    return iface->get_log_extrema(dataset, xmin, xmax, ymin, ymax);
  } else if (iface->get_extrema) {
    return iface->get_extrema(dataset, xmin, xmax, ymin, ymax);
  } else {
    *xmin = *xmax = *ymin = *ymax = 0.;
  }
  return FALSE;
}

gboolean pg_dataset_interpolate(PGDataset *self) {
  PGDatasetInterface *iface;

  iface = PG_DATASET_GET_IFACE(self);
  if (iface->is_interpolation_enabled) {
    return iface->is_interpolation_enabled(self);
  } else {
    g_error(
        "Implementing the `is_interpolation_enabled` interface for PGDataset "
        "is necessary!");
  }
  return FALSE;
}

gboolean pg_dataset_has_valid_standard_deviation(PGDataset *self) {
  PGDatasetInterface *iface;

  iface = PG_DATASET_GET_IFACE(self);
  if (iface->has_valid_standard_deviation) {
    return iface->has_valid_standard_deviation(self);
  } else {
    g_error(
        "Implementing the `has_valid_standard_deviation` interface for "
        "PGDataset is necessary!");
  }
  return FALSE;
}

static gboolean get_extrema(PGDataset *self, gdouble *xmin, gdouble *xmax,
                            gdouble *ymin, gdouble *ymax) {
  PGDatasetIter iter;
  double x, y, ystddev;
  double x_min, y_min;
  double x_max, y_max;
  double y_upper;
  double y_lower;
  const gboolean valid_stddev =
      pg_dataset_has_valid_standard_deviation(PG_DATASET(self));

  x_min = +G_MAXDOUBLE;
  y_min = +G_MAXDOUBLE;
  x_max = -G_MAXDOUBLE;
  y_max = -G_MAXDOUBLE;

  if (pg_dataset_get_iter_first(PG_DATASET(self), &iter)) {
    pg_dataset_get(PG_DATASET(self), &iter, &x, &y, &ystddev);
    x_min = x_max = x;
    y_min = y_max = y;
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
    }
  } else {
    return FALSE;
  }

  *xmin = x_min;
  *ymin = y_min;
  *xmax = x_max;
  *ymax = y_max;
  return TRUE;
}

static void pg_dataset_default_init(PGDatasetInterface *iface) {
  iface->get_marker_style = NULL;
  iface->iter_init = NULL;
  iface->iter_next = NULL;
  iface->iter_prev = NULL;
  iface->get = NULL;
  iface->get_extrema = get_extrema;
  iface->get_log_extrema = NULL;
  iface->get_color = NULL;
  iface->get_marker_line_color = NULL;
  iface->get_marker_fill_color = NULL;
  iface->get_marker_line_width = NULL;
  iface->get_line_width = NULL;
  iface->get_marker_size = NULL;
  iface->get_marker_fill = NULL;
  iface->has_valid_standard_deviation = NULL;
  iface->is_interpolation_enabled = NULL;
  iface->get_length = NULL;
}
