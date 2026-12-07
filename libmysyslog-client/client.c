#include "mysyslog.h"
#include <getopt.h>
#include <stdio.h>
#include <strings.h>

static void
usage (const char *name)
{
  printf ("Usage: %s -m MESSAGE [-l LEVEL] [-d DRIVER] [-f FORMAT] [-p PATH]\n"
          "Levels: DEBUG, INFO, WARN, ERROR, CRITICAL or 0..4\n"
          "Drivers: text/0, json/1; formats: compact/0, spaced/1\n", name);
}

static int
parse_value (const char *arg, const char *const *names, int count)
{
  int i;
  for (i = 0; i < count; i++)
    if (!strcasecmp (arg, names[i]))
      return i;
  if (arg[0] >= '0' && arg[0] < '0' + count && arg[1] == '\0')
    return arg[0] - '0';
  return -1;
}

int
main (int argc, char **argv)
{
  const char *msg = NULL, *path = "./mysyslog.log";
  const char *levels[] = { "DEBUG", "INFO", "WARN", "ERROR", "CRITICAL" };
  const char *drivers[] = { "text", "json" };
  const char *formats[] = { "compact", "spaced" };
  int level = INFO, driver = TEXT_DRIVER, format = COMPACT, opt;
  static const struct option options[] = {
    { "message", required_argument, NULL, 'm' },
    { "level", required_argument, NULL, 'l' },
    { "driver", required_argument, NULL, 'd' },
    { "format", required_argument, NULL, 'f' },
    { "path", required_argument, NULL, 'p' },
    { "help", no_argument, NULL, 'h' },
    { NULL, 0, NULL, 0 }
  };
  while ((opt = getopt_long (argc, argv, "m:l:d:f:p:h", options, NULL)) != -1)
    switch (opt)
      {
      case 'm': msg = optarg; break;
      case 'l': level = parse_value (optarg, levels, 5); break;
      case 'd': driver = parse_value (optarg, drivers, 2); break;
      case 'f': format = parse_value (optarg, formats, 2); break;
      case 'p': path = optarg; break;
      case 'h': usage (argv[0]); return 0;
      default: return 2;
      }
  if (!msg || level < 0 || driver < 0 || format < 0 || optind != argc)
    { fprintf (stderr, "Invalid arguments; use --help\n"); return 2; }
  if (mysyslog (msg, level, driver, format, path) < 0)
    { perror ("mysyslog"); return 1; }
  return 0;
}
