#include "includes/server.h"

int main(void) {
  int sockfd = start_server(PORT);
  if (sockfd == -1) {
    fprintf(stderr, "failed to start server\n");
    return 1;
  }
  struct sockaddr_storage other_addr;
  socklen_t sin_size;
  char s[INET6_ADDRSTRLEN];
  printf("SERVER STARTED! Waiting for connections");
  // the accept() loop
  for (;;) {
    sin_size = sizeof(other_addr);
    int newfd = accept(sockfd, (struct sockaddr*)&other_addr, &sin_size);
    if (newfd == -1) {
      perror("accept");
      continue;
    }
    inet_ntop(other_addr.ss_family, get_in_addr((struct sockaddr*)&other_addr), s, sizeof(s));
    printf("server: %s connected\n", s);
    // Child process
    if (!fork()) {
      close(sockfd);
      if (send(newfd, "hello world", 13, 0) == -1) perror("send");
      close(newfd);
      exit(0);
    }
    close(newfd);
  }

  return 0;
}
