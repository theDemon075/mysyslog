#include "mysyslog.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int
write_log (const char *msg, const char *level, time_t timestamp,
           const char *process, int format, const char *path)
{
  const char *sep = format == SPACED ? "\t" : " ";
  char *message = strdup (msg);
  FILE *file;
  int result;
  int i;

  if (!message)
    return -1;
  for (i = 0; message[i]; i++)
    if (message[i] == '\n' || message[i] == '\r')
      message[i] = ' ';

  file = fopen (path, "a");
  if (!file)
    {
      free (message);
      return -1;
    }
  result = fprintf (file, "%lld%s%s%s%s%s%s\n", (long long) timestamp,
                    sep, level, sep, process, sep, message);
  free (message);
  if (fclose (file) == EOF || result < 0)
    return -1;
  return 0;
}
