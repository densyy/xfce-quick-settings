#ifndef QS_BT_BACKEND_H
#define QS_BT_BACKEND_H

#include "qs-core.h"

typedef struct
{
  gchar    *mac;
  gchar    *name;
  gboolean  paired;
  gboolean  trusted;
  gboolean  connected;
} BtDevice;


typedef enum
{
  BT_SIGNAL_NO_MATCH = 0,
  BT_SIGNAL_CONNECTED_FALSE = 1,
  BT_SIGNAL_CONNECTED_TRUE = 2
} BtSignalMatch;

void bt_device_free (gpointer data);
gchar *bt_get_controller (void);
gboolean bt_powered (const gchar *controller);
void bt_set_powered (gboolean on);
void bt_fill_flags (BtDevice *dev);
gboolean bt_str_contains_ci (const gchar *haystack,
                             const gchar *needle);
gboolean bt_output_is_error (const gchar *output,
                             const gchar *errout);
GList *list_bt_devices (void);


BtSignalMatch bt_signal_event_matches (const gchar *object_path,
                                       const gchar *mac,
                                       GVariant    *changed);


typedef enum
{
  BT_TRUST_OK = 0,
  BT_TRUST_FAILED = 1,
  BT_TRUST_AUTH_FAILED = 2,
  BT_TRUST_NO_AGENT = 3
} BtTrustStatus;


typedef enum
{
  BT_RENAME_OK = 0,
  BT_RENAME_FAILED = 1,
  BT_RENAME_AUTH_FAILED = 2,
  BT_RENAME_NO_AGENT = 3,
  BT_RENAME_NO_DEVICE = 4
} BtRenameStatus;


gboolean bt_mac_is_valid (const gchar *mac);
gboolean bt_alias_is_valid (const gchar *alias);


gchar *bt_build_trust_command (const gchar *mac);


gchar *bt_build_rename_command (const gchar *mac,
                                const gchar *alias);


BtTrustStatus bt_classify_trust_output (const gchar *output,
                                        const gchar *errout);
BtRenameStatus bt_classify_rename_output (const gchar *output,
                                          const gchar *errout);


BtTrustStatus bt_trust_device (const gchar *mac);


gboolean bt_rename_via_dbus (const gchar *mac,
                              const gchar *alias,
                              GError     **error);


typedef gboolean (*BtRenameDbusFn) (const gchar *mac,
                                    const gchar *alias,
                                    GError     **error);
extern BtRenameDbusFn bt_rename_dbus_fn;
void bt_rename_set_dbus_fn (BtRenameDbusFn fn);


BtRenameStatus bt_rename_device (const gchar *mac,
                                const gchar *alias);


typedef enum
{
  BT_REMOVE_OK = 0,
  BT_REMOVE_FAILED = 1,
  BT_REMOVE_AUTH_FAILED = 2,
  BT_REMOVE_NO_AGENT = 3
} BtRemoveStatus;


gchar *bt_build_remove_command (const gchar *mac);


BtRemoveStatus bt_classify_remove_output (const gchar *output,
                                          const gchar *errout);


BtRemoveStatus bt_remove_device (const gchar *mac);


typedef enum
{
  BT_MENU_NONE = 0,
  BT_MENU_TRUST = 1,
  BT_MENU_RENAME = 2,
  BT_MENU_REMOVE = 3
} BtMenuAction;

BtMenuAction bt_menu_action_for_tag (const gchar *tag);


gboolean bt_menu_claim (gpointer item);

#endif
