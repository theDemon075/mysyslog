#include "mysyslog.h"
#include <dlfcn.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>

int
mysyslog (const char *msg, int level, int driver, int format,
          const char *path)
{
  const char *levels[] = { "DEBUG", "INFO", "WARN", "ERROR", "CRITICAL" };
  const char *plugins[] = { "libmysyslog-text.so", "libmysyslog-json.so" };
  const char *error;
  char process[64] = "unknown";
  FILE *comm;
  void *handle;
  log_writer writer;
  int result;
  int saved_errno;

  if (!msg || !path || !*path || level < DEBUG || level > CRITICAL
      || driver < TEXT_DRIVER || driver > JSON_DRIVER
      || format < COMPACT || format > SPACED)
    {
      errno = EINVAL;
      return -1;
    }
  comm = fopen ("/proc/self/comm", "r");
  if (comm)
    {
      if (fgets (process, sizeof process, comm))
        process[strcspn (process, "\n")] = '\0';
      fclose (comm);
    }
  handle = dlopen (plugins[driver], RTLD_NOW | RTLD_LOCAL);
  if (!handle)
    {
      fprintf (stderr, "dlopen: %s\n", dlerror ());
      errno = ENOENT;
      return -1;
    }
  dlerror ();
  writer = (log_writer) dlsym (handle, "write_log");
  error = dlerror ();
  if (error)
    {
      fprintf (stderr, "dlsym: %s\n", error);
      dlclose (handle);
      errno = ENOSYS;
      return -1;
    }
  result = writer (msg, levels[level], time (NULL), process, format, path);
  saved_errno = errno;
  dlclose (handle);
  errno = saved_errno;
  return result;
}
