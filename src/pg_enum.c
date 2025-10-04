#include "pg_enum.h"

GType pg_orientation_get_type(void) {
  static GType t = 0;

  if (!t) {
    static GEnumValue ts[] = {
        {PG_ORIENTATION_INVALID, "INVALID", "invalid"},
        {PG_ORIENTATION_VERTICAL, "VERTICAL", "vertical"},
        {PG_ORIENTATION_HORIZONTAL, "HORIZONTAL", "horizontal"},
        {0, NULL, NULL},
    };
    t = g_enum_register_static("PGOrientationTypes", ts);
  }
  return t;
}

GType pg_position_get_type(void) {
  static GType t = 0;

  if (!t) {
    static GEnumValue ts[] = {
        {PG_POSITION_INVALID, "INVALID", "invalid"},
        {PG_POSITION_TOP, "TOP", "top"},
        {PG_POSITION_BOTTOM, "BOTTOM", "bottom"},
        {PG_POSITION_LEFT, "LEFT", "left"},
        {PG_POSITION_RIGHT, "RIGHT", "right"},
        {0, NULL, NULL},
    };
    t = g_enum_register_static("PGPositionTypes", ts);
  }

  return t;
}

GType pg_heading_get_type(void) {
  static GType t = 0;

  if (!t) {
    static GEnumValue ts[] = {
        {PG_HEADING_IN, "INSIDE", "in"},
        {PG_HEADING_OUT, "OUTSIDE", "out"},
        {0, NULL, NULL},
    };
    t = g_enum_register_static("PGHeadingTypes", ts);
  }

  return t;
}

GType pg_marker_style_get_type(void) {
  static GType t = 0;

  if (!t) {
    static GEnumValue ts[] = {
        {PG_MARKER_STYLE_INVALID, "INVALID", "invalid marker style"},
        {PG_MARKER_STYLE_NONE, "NONE", "none"},
        {PG_MARKER_STYLE_POINT, "POINT", "•"},
        {PG_MARKER_STYLE_SQUARE, "SQUARE", "■"},
        {PG_MARKER_STYLE_TRIANGLE, "TRIANGLE", "▲"},
        {PG_MARKER_STYLE_CROSS, "CROSS", "❌"},
        {0, NULL, NULL},
    };
    t = g_enum_register_static("PGMarkerStyleTypes", ts);
  }

  return t;
}
