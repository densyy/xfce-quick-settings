#ifndef QS_POPUP_H
#define QS_POPUP_H

#include "qs-core.h"


void qs_popup_position (QuickSettings *qs);


void qs_popup_position_at_size (QuickSettings *qs,
                                gint           popup_width,
                                gint           popup_height);


gboolean qs_popup_pointer_on_button (QuickSettings *qs);


gboolean qs_popup_pointer_inside (QuickSettings *qs);


gboolean qs_popup_should_hide (gboolean visible,
                               gboolean grabbed,
                               gboolean on_button,
                               gboolean inside);
gboolean qs_popup_on_focus_out (GtkWidget     *widget,
                                GdkEventFocus *event,
                                gpointer       user_data);
gboolean qs_popup_on_key_press (GtkWidget   *widget,
                                GdkEventKey *event,
                                gpointer     user_data);

#endif
