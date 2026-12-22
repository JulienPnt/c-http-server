#include "logs.h"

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
