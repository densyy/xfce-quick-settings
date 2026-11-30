#ifndef QS_POWER_H
#define QS_POWER_H

#include "qs-core.h"


void power_build_section (GtkWidget *box, QuickSettings *qs);

void power_refresh (QuickSettings *qs);

void power_start (QuickSettings *qs);

void power_stop (QuickSettings *qs);

gboolean power_tick (gpointer data);


gchar       *power_parse_battery_path (const gchar *output);
gboolean     power_parse_detail (const gchar *output,
                                 gint        *percent,
                                 gchar      **state_out,
                                 gchar      **time_out);
const gchar *battery_icon_for_level (gint percent, gboolean charging);

#endif
