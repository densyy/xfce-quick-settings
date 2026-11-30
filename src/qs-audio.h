#ifndef QS_AUDIO_H
#define QS_AUDIO_H

#include "qs-core.h"

typedef enum
{
  AUDIO_NONE = 0,
  AUDIO_PACTL,
  AUDIO_WPCTL
} AudioBackend;


typedef struct
{
  gchar    *id;
  gchar    *label;
  gboolean  is_default;
} AudioDev;


void audio_build_section (GtkWidget *grid, GtkWidget *stack, QuickSettings *qs);

void audio_refresh_volume (QuickSettings *qs);

void audio_refresh_devices (QuickSettings *qs);

#endif
