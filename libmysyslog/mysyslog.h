#ifndef MYSYSLOG_H
#define MYSYSLOG_H

#include <time.h>

enum log_level { DEBUG, INFO, WARN, ERROR, CRITICAL };
enum log_driver { TEXT_DRIVER, JSON_DRIVER };
enum log_format { COMPACT, SPACED };

int mysyslog (const char *msg, int level, int driver, int format,
              const char *path);

typedef int (*log_writer) (const char *, const char *, time_t,
                           const char *, int, const char *);
int write_log (const char *msg, const char *level, time_t timestamp,
               const char *process, int format, const char *path);
#endif
