#include <stdio.h>
#include <time.h>
#include <stdarg.h>

typedef enum _log_level {
  DBG = 0,
  INF,
  WRN,
  ERR
} log_level;

const char* str_log_level[] = {
  "DBG",
  "INF",
  "WRN",
  "ERR"
};

static inline const char* cast_log_level_to_char(const log_level my_log_level){
  return str_log_level[my_log_level];
}


void _log(const log_level my_log_level, const char* my_file, const int my_line, const char* fmt, ...){
  time_t t = time(NULL);
  struct tm tm = *localtime(&t);
  const char* my_str_log_level = cast_log_level_to_char(my_log_level);
  printf("%d-%02d-%02d %02d:%02d:%02d\t[%s]\t%s:%d\t",
         tm.tm_year + 1900,
         tm.tm_mon + 1,
         tm.tm_mday,
         tm.tm_hour,
         tm.tm_min,
         tm.tm_sec,
       my_str_log_level,
       my_file,
       my_line);
  va_list args;
  va_start(args, fmt);
  vprintf(fmt, args);
  va_end(args);
  printf("\r\n");
  return;  
}

#define dbg(...) _log(DBG, __FILE__, __LINE__, __VA_ARGS__);
#define inf(...) _log(INF, __FILE__, __LINE__, __VA_ARGS__);
#define wrn(...) _log(WRN, __FILE__, __LINE__, __VA_ARGS__);
#define err(...) _log(ERR, __FILE__, __LINE__, __VA_ARGS__);

int main(int argc, char* argv[]){
  if (argc < 2){
    err("User must provide a name.");
    return 1;
  }
  dbg("Hello world: %s!", argv[1]);
  inf("Hello world: %s!", argv[1]);
  wrn("Hello world: %s!", argv[1]);
  err("Hello world: %s!", argv[1]);
  return 0;
}
