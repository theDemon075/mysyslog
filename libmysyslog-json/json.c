#include "mysyslog.h"
#include <json-c/json.h>
#include <stdio.h>
#include <errno.h>

int
write_log (const char *msg, const char *level, time_t timestamp,
           const char *process, int format, const char *path)
{
  struct json_object *obj = json_object_new_object ();
  FILE *file;
  int result;
  int flags = format == SPACED ? JSON_C_TO_STRING_SPACED : JSON_C_TO_STRING_PLAIN;

  if (!obj)
    {
      errno = ENOMEM;
      return -1;
    }
  json_object_object_add (obj, "timestamp", json_object_new_int64 (timestamp));
  json_object_object_add (obj, "log_level", json_object_new_string (level));
  json_object_object_add (obj, "process", json_object_new_string (process));
  json_object_object_add (obj, "message", json_object_new_string (msg));

  file = fopen (path, "a");
  if (!file)
    {
      json_object_put (obj);
      return -1;
    }
  result = fprintf (file, "%s\n", json_object_to_json_string_ext (obj, flags));
  json_object_put (obj);
  if (fclose (file) == EOF || result < 0)
    return -1;
  return 0;
}
