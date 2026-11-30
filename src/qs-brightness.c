#include "qs-display.h"
#include "qs-brightness.h"
#include "qs-ui.h"
#include "qs-util.h"

#include <errno.h>
#include <string.h>


#define BRIGHT_DEBOUNCE_MS 70

typedef enum
{
  BRIGHT_UNKNOWN = 0,
  BRIGHT_CTL,
  BRIGHT_SYSFS,
  BRIGHT_XBACK,
  BRIGHT_XRANDR,
  BRIGHT_NONE
} BrightBackend;


static BrightBackend bright_backend = BRIGHT_UNKNOWN;
static gchar *bright_dev = NULL;
static gchar *bright_xout = NULL;
static gchar *bright_ctl_bin = NULL;
static gboolean bright_has_ctl = FALSE;
static gboolean bright_has_xback = FALSE;
static gboolean bright_has_xrandr = FALSE;
static gboolean bright_tools_probed = FALSE;


static const gchar *
bright_sysfs_root (void)
{
  const gchar *dir = g_getenv ("QS_BACKLIGHT_DIR");

  return (dir != NULL && *dir != '\0') ? dir : "/sys/class/backlight";
}

static guint bright_timer_id = 0;
static gint bright_pending_val = -1;

static gboolean
qs_parse_double_checked (const gchar *s,
                         gdouble     *out)
{
  const gchar *p;
  gchar *end = NULL;
  gdouble v;

  if (s == NULL || out == NULL)
    return FALSE;
  p = s;
  while (g_ascii_isspace (*p))
    p++;
  if (*p == '\0')
    return FALSE;
  errno = 0;
  v = g_ascii_strtod (p, &end);
  if (errno != 0 || end == p)
    return FALSE;
  while (*end != '\0' && g_ascii_isspace (*end))
    end++;
  if (*end != '\0')
    return FALSE;
  *out = v;
  return TRUE;
}


static gboolean
bright_valid_dev (const gchar *s)
{
  const gchar *p;

  if (s == NULL || *s == '\0' || strlen (s) > 64)
    return FALSE;
  for (p = s; *p != '\0'; p++)
    if (!g_ascii_isalnum (*p) && *p != '_' && *p != '+' && *p != '-')
      return FALSE;
  return TRUE;
}


static gchar *
pick_backlight_device (void)
{
  GDir *dir = g_dir_open (bright_sysfs_root (), 0, NULL);
  const gchar *e;
  gchar *best = NULL;
  gint best_score = -1;

  if (dir == NULL)
    return NULL;
  while ((e = g_dir_read_name (dir)) != NULL)
    {
      gchar *mp = g_build_filename (bright_sysfs_root (), e,
                                    "max_brightness", NULL);
      gchar *c = NULL;
      gint maxv = 0;
      gboolean ok = FALSE;
      gint score;

      if (g_file_get_contents (mp, &c, NULL, NULL))
        ok = qs_parse_int_checked (c, &maxv);
      g_free (c);
      g_free (mp);
      if (!ok || maxv <= 0)
        continue;
      if (g_str_has_prefix (e, "intel_backlight")
          || strstr (e, "amdgpu") != NULL
          || strstr (e, "nvidia") != NULL
          || g_str_has_prefix (e, "nv_"))
        score = 2;
      else if (g_str_has_prefix (e, "acpi_video"))
        score = 0;
      else
        score = 1;
      if (score > best_score)
        {
          g_free (best);
          best = g_strdup (e);
          best_score = score;
        }
    }
  g_dir_close (dir);
  return best;
}

static void
bright_probe_tools (void)
{
  if (bright_tools_probed)
    return;
  bright_has_ctl = command_exists ("brightnessctl");
  bright_has_xback = command_exists ("xbacklight");
  bright_has_xrandr = command_exists ("xrandr");
  bright_tools_probed = TRUE;
  if (bright_has_ctl && bright_ctl_bin == NULL)
    bright_ctl_bin = g_find_program_in_path ("brightnessctl");
  if (!bright_has_ctl)
    {
      g_free (bright_ctl_bin);
      bright_ctl_bin = NULL;
    }
}


static const gchar *
bright_ensure_dev (void)
{
  if (bright_dev == NULL)
    bright_dev = pick_backlight_device ();
  if (!bright_valid_dev (bright_dev))
    {
      g_free (bright_dev);
      bright_dev = NULL;
    }
  return bright_dev;
}


static BrightBackend
bright_probe_backend (void)
{
  const gchar *dev;

  if (bright_backend != BRIGHT_UNKNOWN)
    return bright_backend;
  bright_probe_tools ();
  if (bright_has_ctl)
    {
      bright_backend = BRIGHT_CTL;
      (void) bright_ensure_dev ();
      return bright_backend;
    }
  dev = bright_ensure_dev ();
  if (dev != NULL)
    {
      bright_backend = BRIGHT_SYSFS;
      return bright_backend;
    }
  if (bright_has_xback)
    {
      bright_backend = BRIGHT_XBACK;
      return bright_backend;
    }
  if (bright_has_xrandr)
    {
      bright_backend = BRIGHT_XRANDR;
      return bright_backend;
    }
  bright_backend = BRIGHT_NONE;
  return bright_backend;
}


static void
bright_invalidate_backend (void)
{
  bright_backend = BRIGHT_UNKNOWN;
  bright_tools_probed = FALSE;
  g_free (bright_ctl_bin);
  bright_ctl_bin = NULL;
}


static gint
bright_read_sysfs (void)
{
  const gchar *dev = bright_ensure_dev ();
  gchar *bright_path = NULL;
  gchar *max_path = NULL;
  gchar *contents = NULL;
  gint brightness = 0;
  gint max_brightness = 0;
  gint value = -1;

  if (dev == NULL)
    return -1;
  bright_path = g_build_filename (bright_sysfs_root (), dev,
                                  "brightness", NULL);
  max_path = g_build_filename (bright_sysfs_root (), dev,
                               "max_brightness", NULL);
  if (g_file_get_contents (bright_path, &contents, NULL, NULL)
      && qs_parse_int_checked (contents, &brightness))
    {
      g_free (contents);
      contents = NULL;
      if (g_file_get_contents (max_path, &contents, NULL, NULL)
          && qs_parse_int_checked (contents, &max_brightness)
          && max_brightness > 0 && brightness >= 0)
        value = (gint) (((gint64) brightness * 100) / max_brightness);
    }
  g_free (contents);
  g_free (bright_path);
  g_free (max_path);
  if (value < 0)
    {

      g_free (bright_dev);
      bright_dev = NULL;
    }
  return value;
}


gchar *
bright_extract_output (const gchar *dump)
{
  gchar **lines;
  gint i;
  gchar *name = NULL;

  if (dump == NULL)
    return NULL;
  lines = g_strsplit (dump, "\n", -1);
  for (i = 0; lines[i] != NULL && name == NULL; i++)
    {
      if (strstr (lines[i], " connected") != NULL)
        {
          gchar **tok = g_strsplit (lines[i], " ", 2);

          if (tok[0] != NULL && valid_monitor_shared (tok[0]))
            name = g_strdup (tok[0]);
          g_strfreev (tok);
        }
    }
  g_strfreev (lines);
  return name;
}

static void
bright_apply_to_slider (QuickSettings *qs,
                        gint           value)
{
  if (g_atomic_int_get (&qs->dead) || qs->bright_scale == NULL)
    return;
  qs->updating = TRUE;


  gtk_range_set_value (GTK_RANGE (qs->bright_scale),
                       CLAMP (value, BRIGHTNESS_MIN, 100));
  gtk_widget_set_sensitive (qs->bright_scale, TRUE);
  gtk_widget_set_tooltip_text (qs->bright_scale, "Screen brightness");
  qs->updating = FALSE;
}

static void
bright_disable_slider (QuickSettings *qs)
{
  if (g_atomic_int_get (&qs->dead) || qs->bright_scale == NULL)
    return;
  qs->updating = TRUE;
  gtk_widget_set_sensitive (qs->bright_scale, FALSE);
  gtk_widget_set_tooltip_text (qs->bright_scale, "Brightness unavailable");
  qs->updating = FALSE;
}


static void
bright_on_xrandr (const gchar *output,
                  const gchar *errout,
                  gboolean     ok,
                  gpointer     user_data);

static void
bright_on_xback (const gchar *output,
                 const gchar *errout,
                 gboolean     ok,
                 gpointer     user_data);

static void
bright_on_ctl2 (const gchar *output,
                const gchar *errout,
                gboolean     ok,
                gpointer     user_data)
{
  QuickSettings *qs = user_data;
  gint value = -1;

  (void) errout;
  if (g_atomic_int_get (&qs->dead))
    {
      qs_unref (qs);
      return;
    }
  if (ok && output != NULL)
    value = parse_first_percent (output);
  if (value >= 0)
    {
      bright_apply_to_slider (qs, value);
      qs_unref (qs);
      return;
    }
  bright_invalidate_backend ();
  value = bright_read_sysfs ();
  if (value >= 0)
    {
      bright_probe_backend ();
      bright_apply_to_slider (qs, value);
      qs_unref (qs);
      return;
    }
  bright_probe_tools ();
  if (bright_has_xback)
    {
      run_command_async ("xbacklight -get", bright_on_xback, qs);
      return;
    }
  if (bright_has_xrandr)
    {
      run_command_async ("xrandr --verbose", bright_on_xrandr, qs);
      return;
    }
  bright_disable_slider (qs);
  qs_unref (qs);
}

static void
bright_on_ctl (const gchar *output,
               const gchar *errout,
               gboolean     ok,
               gpointer     user_data)
{
  QuickSettings *qs = user_data;
  gint value = -1;

  (void) errout;
  if (g_atomic_int_get (&qs->dead))
    {
      qs_unref (qs);
      return;
    }
  if (ok && output != NULL)
    value = parse_first_percent (output);
  if (value >= 0)
    {
      bright_apply_to_slider (qs, value);
      qs_unref (qs);
      return;
    }

  run_command_async ("brightnessctl -m", bright_on_ctl2, qs);
}

static void
bright_on_xback (const gchar *output,
                 const gchar *errout,
                 gboolean     ok,
                 gpointer     user_data)
{
  QuickSettings *qs = user_data;
  gint value = -1;

  (void) errout;
  if (g_atomic_int_get (&qs->dead))
    {
      qs_unref (qs);
      return;
    }
  if (ok && output != NULL)
    {
      gdouble d = 0;

      if (qs_parse_double_checked (output, &d))
        value = (gint) d;
    }
  if (value >= 0)
    {
      bright_apply_to_slider (qs, CLAMP (value, 0, 100));
      qs_unref (qs);
      return;
    }
  bright_probe_tools ();
  if (bright_has_xrandr)
    {
      run_command_async ("xrandr --verbose", bright_on_xrandr, qs);
      return;
    }
  bright_disable_slider (qs);
  qs_unref (qs);
}

static void
bright_on_xrandr (const gchar *output,
                  const gchar *errout,
                  gboolean     ok,
                  gpointer     user_data)
{
  QuickSettings *qs = user_data;
  gint value = -1;

  (void) errout;
  if (g_atomic_int_get (&qs->dead))
    {
      qs_unref (qs);
      return;
    }
  if (ok && output != NULL)
    {
      const gchar *p = strstr (output, "Brightness:");

      if (p != NULL)
        {
          gdouble d = 0;

          if (qs_parse_double_checked (p + 11, &d))
            value = (gint) (d * 100.0 + 0.5);
        }

      if (bright_xout == NULL)
        bright_xout = bright_extract_output (output);
    }
  if (value >= 0)
    bright_apply_to_slider (qs, value);
  else
    bright_disable_slider (qs);
  qs_unref (qs);
}


typedef struct
{
  QuickSettings *qs;
  gint           value;
} BrightSet;

static void
bright_set_output_done (const gchar *output,
                        const gchar *errout,
                        gboolean     ok,
                        gpointer     user_data)
{
  BrightSet *b = user_data;
  QuickSettings *qs = b->qs;

  (void) errout;
  if (!g_atomic_int_get (&qs->dead) && ok && output != NULL)
    {
      gchar *name = bright_extract_output (output);

      if (name != NULL)
        {
          gchar *qname;
          gchar *cmd;

          g_free (bright_xout);
          bright_xout = name;
          qname = g_shell_quote (bright_xout);
          cmd = g_strdup_printf ("xrandr --output %s --brightness %.2f",
                                 qname, b->value / 100.0);
          g_free (qname);
          spawn_command (cmd);
          g_free (cmd);
        }
    }
  qs_unref (qs);
  g_free (b);
}


static void
bright_warmup_done (const gchar *output,
                    const gchar *errout,
                    gboolean     ok,
                    gpointer      user_data)
{
  gint vout = GPOINTER_TO_INT (user_data);

  (void) errout;
  if (!ok || output == NULL)
    return;
  {
    gchar *name = bright_extract_output (output);

    if (name != NULL)
      {
        gchar *qname;
        gchar *cmd;

        g_free (bright_xout);
        bright_xout = name;
        qname = g_shell_quote (bright_xout);
        cmd = g_strdup_printf ("xrandr --output %s --brightness %.2f",
                               qname, vout / 100.0);
        g_free (qname);
        spawn_command (cmd);
        g_free (cmd);
      }
  }
}

static void
set_brightness_percent (gint value)
{
  BrightBackend be;
  const gchar *dev;

  value = CLAMP (value, BRIGHTNESS_MIN, 100);
  be = bright_probe_backend ();

  if (be == BRIGHT_CTL)
    {
      gchar *cmd;

      bright_probe_tools ();
      dev = bright_ensure_dev ();
      if (dev != NULL && bright_ctl_bin != NULL && bright_valid_dev (dev))
        {


          cmd = g_strdup_printf ("%s -d %s set %d%%",
                                 bright_ctl_bin, dev, value);
        }
      else if (bright_ctl_bin != NULL)
        {
          cmd = g_strdup_printf ("%s set %d%%", bright_ctl_bin, value);
        }
      else
        {
          cmd = g_strdup_printf ("brightnessctl set %d%%", value);
        }
      spawn_command (cmd);
      g_free (cmd);
      return;
    }

  dev = bright_ensure_dev ();
  if (dev != NULL)
    {
      gchar *max_path = g_build_filename (bright_sysfs_root (), dev,
                                          "max_brightness", NULL);
      gchar *contents = NULL;
      gint max_brightness = 0;

      if (g_file_get_contents (max_path, &contents, NULL, NULL)
          && qs_parse_int_checked (contents, &max_brightness)
          && max_brightness > 0)
        {
          gchar *bright_path = g_build_filename (bright_sysfs_root (),
                                                 dev, "brightness", NULL);
          gchar *cmd = g_strdup_printf ("%d",
                                        (gint) (((gint64) value
                                                 * max_brightness) / 100));


          if (g_file_set_contents (bright_path, cmd, -1, NULL))
            {
              g_free (cmd);
              g_free (bright_path);
              g_free (contents);
              g_free (max_path);
              return;
            }
          g_free (cmd);
          g_free (bright_path);
        }
      g_free (contents);
      g_free (max_path);
      bright_probe_tools ();
      if (bright_has_xback)
        {
          gchar *cmd = g_strdup_printf ("xbacklight -set %d", value);

          spawn_command (cmd);
          g_free (cmd);
          return;
        }
    }
  else
    {
      bright_probe_tools ();
      if (bright_has_xback)
        {
          gchar *cmd = g_strdup_printf ("xbacklight -set %d", value);

          spawn_command (cmd);
          g_free (cmd);
          return;
        }
    }

  bright_probe_tools ();
  if (bright_has_xrandr && dev == NULL)
    {


      gint vout = MAX (value, BRIGHTNESS_MIN_XRANDR);

      if (bright_xout != NULL && valid_monitor_shared (bright_xout))
        {
          gchar *qname = g_shell_quote (bright_xout);
          gchar *cmd = g_strdup_printf ("xrandr --output %s --brightness %.2f",
                                        qname, vout / 100.0);

          g_free (qname);
          spawn_command (cmd);
          g_free (cmd);
        }
      else
        {


          run_command_async ("xrandr --query",
                             bright_warmup_done,
                             GINT_TO_POINTER (vout));
        }
    }
}


static void
bright_set_for_qs (QuickSettings *qs,
                   gint           value)
{
  BrightBackend be;

  value = CLAMP (value, BRIGHTNESS_MIN, 100);
  be = bright_probe_backend ();

  if (be == BRIGHT_XRANDR || (be != BRIGHT_CTL && be != BRIGHT_SYSFS
                              && be != BRIGHT_XBACK))
    {
      const gchar *dev = bright_ensure_dev ();

      bright_probe_tools ();
      if (dev == NULL && bright_has_xrandr)
        {
          gint vout = MAX (value, BRIGHTNESS_MIN_XRANDR);

          if (bright_xout != NULL && valid_monitor_shared (bright_xout))
            {
              gchar *qname = g_shell_quote (bright_xout);
              gchar *cmd = g_strdup_printf ("xrandr --output %s "
                                            "--brightness %.2f",
                                            qname, vout / 100.0);

              g_free (qname);
              spawn_command (cmd);
              g_free (cmd);
              return;
            }
          if (bright_has_xrandr)
            {
              BrightSet *b = g_new0 (BrightSet, 1);

              b->value = vout;
              b->qs = qs;
              qs_ref (qs);
              run_command_async ("xrandr --verbose",
                                 bright_set_output_done, b);
              return;
            }
        }
    }
  set_brightness_percent (value);
}

static gboolean
bright_debounce_fire (gpointer user_data)
{
  QuickSettings *qs = user_data;
  gint v;

  bright_timer_id = 0;
  v = bright_pending_val;
  bright_pending_val = -1;
  if (!g_atomic_int_get (&qs->dead) && v >= 0)
    bright_set_for_qs (qs, v);
  qs_unref (qs);
  return G_SOURCE_REMOVE;
}

void
on_brightness_changed (GtkRange *range,
                       gpointer  user_data)
{
  QuickSettings *qs = user_data;
  gint value;

  if (qs->updating)
    return;
  if (!gtk_widget_is_sensitive (GTK_WIDGET (range)))
    return;
  value = (gint) (gtk_range_get_value (range) + 0.5);
  bright_pending_val = value;
  if (bright_timer_id != 0)
    return;
  qs_ref (qs);
  bright_timer_id = g_timeout_add (BRIGHT_DEBOUNCE_MS,
                                   bright_debounce_fire, qs);
}

void
bright_stop (void)
{
  if (bright_timer_id != 0)
    {
      g_source_remove (bright_timer_id);
      bright_timer_id = 0;
    }
  bright_pending_val = -1;
}


void
display_refresh_brightness (QuickSettings *qs)
{
  BrightBackend be;
  gint value;

  if (g_atomic_int_get (&qs->dead) || qs->bright_scale == NULL)
    return;
  be = bright_probe_backend ();

  if (be == BRIGHT_SYSFS)
    {

      value = bright_read_sysfs ();
      if (value >= 0)
        {
          bright_apply_to_slider (qs, value);
        }
      else
        {


          bright_invalidate_backend ();
          be = bright_probe_backend ();
          if (be == BRIGHT_SYSFS)
            bright_disable_slider (qs);
          else
            display_refresh_brightness (qs);
        }
      return;
    }
  if (be == BRIGHT_CTL)
    {
      qs_ref (qs);

      run_command_async ("brightnessctl -c backlight -m",
                         bright_on_ctl, qs);
      return;
    }
  if (be == BRIGHT_XBACK)
    {
      qs_ref (qs);
      run_command_async ("xbacklight -get", bright_on_xback, qs);
      return;
    }
  if (be == BRIGHT_XRANDR)
    {
      qs_ref (qs);
      run_command_async ("xrandr --verbose", bright_on_xrandr, qs);
      return;
    }
  bright_disable_slider (qs);
}
