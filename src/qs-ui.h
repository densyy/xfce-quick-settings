#ifndef QS_UI_H
#define QS_UI_H

#include "qs-core.h"


#define QS_MAIN_ICON_PX 24
#define QS_ROW_ICON_PX 20
#define QS_META_ICON_PX 16
#define QS_PAGE_PAD 12
#define QS_SECTION_GAP 12
#define QS_INNER_GAP 8
#define QS_TIGHT_GAP 4


#define QS_CONTENT_PAD 10

void ui_add_class (GtkWidget   *widget,
                   const gchar *cls);

void ui_load_css (void);

GtkWidget *make_group (GtkWidget   *box,
                       const gchar *title);
void make_slider_row (GtkWidget    *grid,
                      gint          row,
                      gdouble       max,
                      const gchar  *icon_name,
                      const gchar  *tooltip,
                      GtkWidget   **icon_out,
                      GtkWidget   **scale_out);
void set_tile_active (GtkWidget *tile,
                      gboolean   active);


GtkWidget *make_nav_tile (GtkWidget    *box,
                          const gchar  *icon_name,
                          const gchar  *title,
                          GtkWidget   **sub_out);
GtkWidget *make_mini_tile (GtkWidget    *box,
                           const gchar  *icon_name,
                           const gchar  *title,
                           GtkWidget   **sub_out);


GtkWidget *build_device_page (const gchar *title,
                              const gchar *scan_label,
                              GtkWidget  **switch_out,
                              GtkWidget  **scan_out,
                              GtkWidget  **list_out,
                              GtkWidget  **status_out,
                              GtkWidget  **back_out);
void clear_list_box (GtkWidget *list);
GtkWidget *make_placeholder_row (const gchar *text);


void ui_add_separator (GtkWidget *box);

GtkWidget *make_sub_page (const gchar *title,
                          GtkWidget  **back_out);
void show_main_page (QuickSettings *qs);

#endif
