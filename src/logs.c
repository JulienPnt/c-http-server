#include "logs.h"

#include <stdarg.h>
#include <stdio.h>
#include <time.h>

const char *str_log_level[] = {"DBG", "INF", "WRN", "ERR"};

static inline const char *cast_log_level_to_char(const log_level my_log_level) {
  return str_log_level[my_log_level];
}

void _log(const log_level my_log_level, const char *my_file, const int my_line,
          const char *fmt, ...) {
  time_t t = time(NULL);
  struct tm tm = *localtime(&t);
  const char *my_str_log_level = cast_log_level_to_char(my_log_level);
  printf("%d-%02d-%02d %02d:%02d:%02d\t[%s]\t%s:%d\t", tm.tm_year + 1900,
         tm.tm_mon + 1, tm.tm_mday, tm.tm_hour, tm.tm_min, tm.tm_sec,
         my_str_log_level, my_file, my_line);
  va_list args;
  va_start(args, fmt);
  vprintf(fmt, args);
  va_end(args);
  printf("\r\n");
  return;
}
