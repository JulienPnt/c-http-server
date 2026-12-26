#include "logs.h"

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define LOCALHOST "localhost"

int main(int argc, char* argv[]){
  inf("Server is starting...");
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  if ( fd < 0) {
    err("Failed to open a file descriptor");
    return 1;
  }
  const struct sockaddr_in my_sock_addr = {
    .sin_family = AF_INET,
    .sin_port = 8080,
    .sin_addr.s_addr = htonl(INADDR_LOOPBACK)  };

  if(bind(fd, (const struct sockaddr*)&my_sock_addr, sizeof(my_sock_addr))){
    err("Failed to bind socket to localhost");
    return 2;
  }
  return 0;
}
