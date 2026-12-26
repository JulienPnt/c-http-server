#include "logs.h"

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

int main(int argc, char* argv[]){
  inf("Server is starting...");
  int fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  if ( fd < 0) {
    err("Failed to open a file descriptor");
    return 1;
  }
  const struct sockaddr_in my_sock_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(9080),
    .sin_addr.s_addr = htonl(INADDR_LOOPBACK)  };
  if(bind(fd, (const struct sockaddr*)&my_sock_addr, sizeof(my_sock_addr))){
    err("Failed to bind socket to localhost");
    return 2;
  }
  if(listen(fd, 0)){
    err("Failed to enter in listenning mode");
    return 3;
  }
  struct sockaddr client_sockaddr = {0};
  socklen_t client_socklen = 0;
  inf("Server is waiting for a client")
  int client_fd = accept(fd, &client_sockaddr, &client_socklen);
  if (client_fd < 0){
    err("Failed to get client file descriptor");
    return 4;
  }

  inf("Server is connected to: 0x%.2X (0x%.2X)",
      client_sockaddr.sa_data,
      client_sockaddr.sa_family);
  return 0;
}
