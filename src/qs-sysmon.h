#ifndef QS_SYSMON_H
#define QS_SYSMON_H

#include "qs-core.h"


typedef struct
{
  gchar   *name;
  gchar   *text;
  gdouble  fraction;
} SysmonDisk;


void sysmon_build_section (GtkWidget *box, GtkWidget *stack, QuickSettings *qs);

void sysmon_stop (QuickSettings *qs);


gboolean sysmon_read_memory (guint64 *total_kb,
                             guint64 *avail_kb);
gdouble sysmon_read_cpu (QuickSettings *qs);
GPtrArray *sysmon_read_disks (void);
void sysmon_free_disks (GPtrArray *disks);
gchar *sysmon_bytes_text (guint64 bytes,
                          guint64 total);

#endif
