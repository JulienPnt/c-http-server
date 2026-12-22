#ifndef LOGS_H
#define LOGS_H

typedef enum _log_level {
  DBG = 0,
  INF,
  WRN,
  ERR
} log_level;


void _log(const log_level my_log_level, const char *my_file, const int my_line,
          const char *fmt, ...);

#define dbg(...) _log(DBG, __FILE__, __LINE__, __VA_ARGS__);
#define inf(...) _log(INF, __FILE__, __LINE__, __VA_ARGS__);
#define wrn(...) _log(WRN, __FILE__, __LINE__, __VA_ARGS__);
#define err(...) _log(ERR, __FILE__, __LINE__, __VA_ARGS__);

#endif
