#ifndef QS_MONITOR_DATA_H
#define QS_MONITOR_DATA_H

#include "qs-core.h"

static const gchar *SCALE_FACTORS[] = { "1", "1.25", "1.5", "1.75", "2" };

typedef struct
{
  gchar    *name;
  GList    *modes;
  gchar    *current;
  gboolean  header_active;
  gboolean  active;
} QsMonInfo;

typedef struct
{
  GList *mons;
  gint   n_connected;
  gint   n_active;
} QsDisplaySnap;

gboolean     valid_monitor_shared (const gchar *s);
gboolean     valid_mode           (const gchar *s);
gboolean     valid_scale          (const gchar *s);
void         qs_mon_info_free     (gpointer data);
void         qs_display_snap_free (QsDisplaySnap *snap);
gboolean     header_has_geometry  (const gchar *header);
QsDisplaySnap *qs_display_snap_new (const gchar *output);
QsMonInfo   *qs_snap_find         (QsDisplaySnap *snap,
                                  const gchar   *name);

#endif
