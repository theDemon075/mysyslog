#include "mysyslog.h"
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static volatile sig_atomic_t running = 1;
static volatile sig_atomic_t reload = 0;
struct config { char path[4096]; int driver; int format; };

static void
handle_signal (int sig)
{
  if (sig == SIGHUP)
    reload = 1;
  else
    running = 0;
}

static int
read_config (const char *name, struct config *cfg)
{
  struct config next = { "/var/log/mysyslog.log", TEXT_DRIVER, COMPACT };
  FILE *file = fopen (name, "r");
  char line[8192];
  char *value;
  int valid = 1;

  if (!file)
    {
      perror (name);
      return -1;
    }
  while (valid && fgets (line, sizeof line, file))
    {
      line[strcspn (line, "\r\n")] = '\0';
      if (line[0] == '#' || line[0] == '\0')
        continue;
      value = strchr (line, '=');
      if (!value)
        {
          valid = 0;
          break;
        }
      *value = '\0';
      value++;

      if (!strcmp (line, "path") && *value && strlen (value) < sizeof next.path)
        strcpy (next.path, value);
      else if (!strcmp (line, "driver"))
        {
          if (!strcmp (value, "text") || !strcmp (value, "0"))
            next.driver = TEXT_DRIVER;
          else if (!strcmp (value, "json") || !strcmp (value, "1"))
            next.driver = JSON_DRIVER;
          else
            valid = 0;
        }
      else if (!strcmp (line, "format"))
        {
          if (!strcmp (value, "compact") || !strcmp (value, "0"))
            next.format = COMPACT;
          else if (!strcmp (value, "spaced") || !strcmp (value, "1"))
            next.format = SPACED;
          else
            valid = 0;
        }
      else
        valid = 0;
    }
  if (ferror (file))
    valid = 0;
  fclose (file);
  if (!valid)
    {
      fprintf (stderr, "Invalid configuration: %s\n", name);
      return -1;
    }
  *cfg = next;
  return 0;
}

int
main (int argc, char **argv)
{
  const char *config_path = argc == 2 ? argv[1] : "/etc/mysyslog/mysyslog.cfg";
  const char *messages[] = { "Diagnostic check", "Heartbeat", "Warning sample",
                             "Error sample", "Critical sample" };
  struct config cfg;
  struct sigaction action = { 0 };
  int level = DEBUG;
  if (argc > 2 || read_config (config_path, &cfg) < 0) return 1;
  action.sa_handler = handle_signal;
  sigemptyset (&action.sa_mask);
  if (sigaction (SIGTERM, &action, NULL) < 0
      || sigaction (SIGINT, &action, NULL) < 0
      || sigaction (SIGHUP, &action, NULL) < 0)
    { perror ("sigaction"); return 1; }
  while (running)
    {
      if (reload)
        {
          reload = 0;
          if (read_config (config_path, &cfg) < 0)
            fprintf (stderr, "Keeping previous configuration\n");
        }
      if (mysyslog (messages[level], level, cfg.driver, cfg.format, cfg.path) < 0)
        perror ("mysyslog");
      level = (level + 1) % 5;
      sleep (3);
    }
  return 0;
}
