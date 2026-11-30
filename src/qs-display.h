#ifndef QS_DISPLAY_H
#define QS_DISPLAY_H

#include "qs-core.h"


#define BRIGHTNESS_MIN 5
#define BRIGHTNESS_MIN_XRANDR 30


void display_build_section (GtkWidget *grid, GtkWidget *stack, QuickSettings *qs);

void display_refresh_brightness (QuickSettings *qs);

void display_refresh_tile (QuickSettings *qs);


void on_brightness_changed (GtkRange *range, gpointer user_data);
void bright_stop (void);


gboolean night_available (void);
void night_update_sub (QuickSettings *qs);
GtkWidget *make_night_button (GtkWidget   *box,
                              const gchar *icon_name,
                              const gchar *label,
                              const gchar *temp,
                              gpointer     user_data);


GtkWidget *make_combo_row (GtkWidget   *grid,
                           gint         row,
                           const gchar *icon_name,
                           const gchar *tooltip);

gboolean valid_monitor_shared (const gchar *s);
void display_load_async (QuickSettings *qs);
void on_mon_changed (GtkComboBox *combo, gpointer user_data);
void on_mode_changed (GtkComboBox *combo, gpointer user_data);
void on_scale_changed (GtkComboBox *combo, gpointer user_data);
void on_mon_power_changed (GObject *obj, GParamSpec *pspec,
                           gpointer user_data);

#endif
