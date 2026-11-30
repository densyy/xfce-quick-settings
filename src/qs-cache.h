#ifndef QS_CACHE_H
#define QS_CACHE_H
#include "qs-core.h"
#define QS_CACHE_TTL_FAST_S 15
#define QS_CACHE_TTL_SLOW_S 300
#define QS_CACHE_DEBOUNCE_MS 500
void qs_cache_load (QuickSettings *qs);
void qs_cache_save (QuickSettings *qs);
void qs_cache_schedule_save (QuickSettings *qs);
void qs_cache_stop (void);


gchar *qs_cache_read_display_scale (const gchar *output);
#endif
