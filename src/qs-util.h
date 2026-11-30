#ifndef QS_UTIL_H
#define QS_UTIL_H

#include "qs-core.h"


typedef void (*QsCmdDone) (const gchar *output,
                           const gchar *errout,
                           gboolean     ok,
                           gpointer     user_data);

gboolean command_exists (const gchar *name);

gchar *run_command (const gchar *cmdline);
void spawn_command (const gchar *cmdline);
gboolean qs_run_sync_capture (const gchar *cmdline,
                              gchar      **out,
                              gchar      **errout,
                              gint        *status_out);
void run_command_async (const gchar *cmdline,
                        QsCmdDone    done,
                        gpointer     user_data);


void run_command_async_timeout (const gchar *cmdline,
                                QsCmdDone    done,
                                gpointer     user_data,
                                guint        timeout_secs);

gchar **split_terse_line (const gchar *line,
                          gint         expected_fields);


gboolean qs_parse_int_checked (const gchar *s, gint *out);

gint parse_first_percent (const gchar *text);

#endif
