#ifndef SRC_PG_ENUM_
#define SRC_PG_ENUM_

#include <gtk/gtk.h>

typedef enum {
  PG_ORIENTATION_INVALID = 0,
  PG_ORIENTATION_VERTICAL = 1,
  PG_ORIENTATION_HORIZONTAL = 2
} PGOrientation;

#define PG_TYPE_ORIENTATION (pg_orientation_get_type())
GType pg_orientation_get_type(void);

typedef enum {
  PG_POSITION_INVALID = 0,
  PG_POSITION_TOP = 1,
  PG_POSITION_BOTTOM = 2,
  PG_POSITION_LEFT = 3,
  PG_POSITION_RIGHT = 4
} PGPosition;

#define PG_TYPE_POSITION (pg_position_get_type())
GType pg_position_get_type(void);

typedef enum {
  PG_HEADING_IN = 1,
  PG_HEADING_OUT = 2,
} PGHeading;

#define PG_TYPE_HEADING (pg_heading_get_type())
GType pg_heading_get_type(void);

typedef enum {
  PG_PLOT_SCALE_EXP = 1,
  PG_PLOT_SCALE_LIN = 2,
  PG_PLOT_SCALE_LOG = 3,
} PGScaleType;

typedef enum {
  PG_MARKER_STYLE_INVALID = 0,
  PG_MARKER_STYLE_NONE = 1,
  PG_MARKER_STYLE_POINT = 2,
  PG_MARKER_STYLE_SQUARE = 3,
  PG_MARKER_STYLE_TRIANGLE = 4,
  PG_MARKER_STYLE_CROSS = 5
} PGMarkerStyle;

#define PG_TYPE_MARKER_STYLE (pg_marker_style_get_type())
GType pg_marker_style_get_type(void);

#endif  // SRC_PG_ENUM_
