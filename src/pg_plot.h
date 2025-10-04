
#ifndef SRC_PG_PLOT_H_
#define SRC_PG_PLOT_H_

#include <gtk/gtk.h>
#include <stdbool.h>

#include "pg_dataset_interface.h"
#include "pg_enum.h"
#include "pg_scale_interface.h"

G_BEGIN_DECLS

#define PG_TYPE_PLOT (pg_plot_get_type())
#define PG_PLOT(obj) (G_TYPE_CHECK_INSTANCE_CAST((obj), PG_TYPE_PLOT, PGPlot))
#define PG_PLOT_CONST(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST((obj), PG_TYPE_PLOT, PGPlot const))
#define PG_PLOT_CLASS(klass) \
  (G_TYPE_CHECK_CLASS_CAST((klass), PG_TYPE_PLOT, PGPlotClass))
#define PG_IS_PLOT(obj) (G_TYPE_CHECK_INSTANCE_TYPE((obj), PG_TYPE_PLOT))
#define PG_IS_PLOT_CLASS(klass) (G_TYPE_CHECK_CLASS_TYPE((klass), PG_TYPE_PLOT))
#define PG_PLOT_GET_CLASS(obj) \
  (G_TYPE_INSTANCE_GET_CLASS((obj), PG_TYPE_PLOT, PGPlotClass))

typedef struct _PGPlot PGPlot;
typedef struct _PGPlotClass PGPlotClass;
typedef struct _PGPlotPrivate PGPlotPrivate;

struct _PGPlot {
  GtkDrawingArea parent;

  PGPlotPrivate *priv;
};

struct _PGPlotClass {
  GtkDrawingAreaClass parent_class;
};

GType pg_plot_get_type(void) G_GNUC_CONST;
PGPlot *pg_plot_new(PGScale *scale_x, PGScale *scale_y);
gint pg_plot_add_dataset(PGPlot *plot, PGDataset *dataset);
PGDataset *pg_plot_remove_dataset(PGPlot *plot, gint datasetid);
PGDataset *pg_plot_get_dataset(PGPlot *plot, gint datasetid);
void pg_plot_set_fixed_x_size(PGPlot *plot, gdouble min_x, gdouble max_x);
void pg_plot_set_fixed_y_size(PGPlot *plot, gdouble min_y, gdouble max_y);
void pg_plot_set_dynamic_x_size(PGPlot *plot, gboolean dyn);
void pg_plot_set_dynamic_y_size(PGPlot *plot, gboolean dyn);
void pg_plot_set_grid_visible(PGPlot *plot, gboolean visible);
void pg_plot_set_scale_x(PGPlot *plot, PGScale *scale_x);
void pg_plot_set_scale_y(PGPlot *plot, PGScale *scale_y);
void pg_plot_set_background_color(PGPlot *plot, GdkRGBA *color);
void pg_plot_set_border_color(PGPlot *plot, GdkRGBA *color);

G_END_DECLS

#endif  // SRC_PG_PLOT_H_
