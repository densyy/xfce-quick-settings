#ifndef QS_BT_SIGNAL_H
#define QS_BT_SIGNAL_H

#include "qs-core.h"


typedef struct BtSignalWatchPrivate BtSignalWatch;


typedef void (*BtSignalChangedCb) (const gchar *object_path,
                                   GVariant    *changed_properties,
                                   const gchar *sender_name,
                                   gpointer     user_data);


BtSignalWatch *bt_signal_subscribe (BtSignalChangedCb  cb,
                                    gpointer           user_data,
                                    GError           **error);


BtSignalWatch *bt_signal_watch_new_for_test (BtSignalChangedCb cb,
                                             gpointer          user_data);


typedef BtSignalWatch *(*BtSignalSubscribeFn) (BtSignalChangedCb  cb,
                                               gpointer           user_data,
                                               GError           **error);
extern BtSignalSubscribeFn bt_signal_subscribe_fn;
void bt_signal_set_subscribe_fn (BtSignalSubscribeFn fn);


void bt_signal_test_emit (BtSignalWatch *watch,
                          const gchar   *object_path,
                          GVariant      *changed_properties,
                          const gchar   *sender_name);


void bt_signal_unsubscribe (BtSignalWatch *watch);

#endif
