#ifndef QS_NOTIFY_H
#define QS_NOTIFY_H

#include "qs-core.h"


void notify_build_section (GtkWidget *box, GtkWidget *stack, QuickSettings *qs);

void notify_update_tile (QuickSettings *qs);

void notify_refresh_tile_async (QuickSettings *qs);

#endif
