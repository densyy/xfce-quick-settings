#ifndef QS_NET_H
#define QS_NET_H

#include "qs-core.h"


void net_build_section (GtkWidget *box, GtkWidget *stack, QuickSettings *qs);

void net_update_tiles (QuickSettings *qs);


void net_refresh_bt_tile (QuickSettings *qs);


void net_cleanup (void);


void wifi_show_page (QuickSettings *qs);
void wifi_update_tile (QuickSettings *qs);
void wifi_refresh_tile_async (QuickSettings *qs);
void wifi_build_page (GtkWidget     *stack,
                      QuickSettings *qs,
                      GtkWidget    **back_out);
void wifi_free_cache (void);


void bt_show_page (QuickSettings *qs);
void bt_update_tile_cached (QuickSettings *qs);
void bt_refresh_tile_async (QuickSettings *qs);
void bt_build_page (GtkWidget     *stack,
                    QuickSettings *qs,
                    GtkWidget    **back_out);
void bt_free_caches (void);
void bt_cancel_all (void);


void bt_trust_row (QuickSettings *qs,
                   GtkListBoxRow *row);

void bt_rename_row (QuickSettings *qs,
                    GtkListBoxRow *row);


void bt_rename_apply (QuickSettings *qs,
                      const gchar   *mac,
                      const gchar   *alias);


void bt_remove_row (QuickSettings *qs,
                    GtkListBoxRow *row);


void bt_remove_apply (QuickSettings *qs,
                      const gchar   *mac);

#endif
