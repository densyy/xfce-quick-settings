#ifndef QS_BT_AGENT_H
#define QS_BT_AGENT_H

#include "qs-core.h"


#define QS_BT_AGENT_OBJECT_PATH "/org/xfce/QuickSettings/Agent1"
#define QS_BT_AGENT_REJECTED "org.bluez.Error.Rejected"
#define QS_BT_AGENT_CAPABILITY "KeyboardDisplay"

typedef struct QsBtAgent QsBtAgent;


gchar *qs_bt_agent_device_path_for_mac (const gchar *mac);


gboolean qs_bt_agent_path_matches (const gchar *target_path,
                                   const gchar *request_path);


gboolean qs_bt_agent_is_target (const QsBtAgent *agent,
                                const gchar     *request_path);


const gchar *qs_bt_agent_get_target (const QsBtAgent *agent);


gchar *qs_bt_agent_ask_pin (QsBtAgent *agent,
                            GtkWindow *parent);


QsBtAgent *qs_bt_agent_register (const gchar  *mac,
                                 GtkWindow    *parent,
                                 GError      **error);


void qs_bt_agent_unregister (QsBtAgent *agent);

#endif
