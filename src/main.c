#include "includes/server.h"
#include "includes/http.h"

int main(void) {
  int sockfd = start_server(PORT);
  if (sockfd == -1) {
    fprintf(stderr, "failed to start server\n");
    return 1;
  }
  struct sockaddr_storage other_addr;
  socklen_t sin_size;
  char s[INET6_ADDRSTRLEN];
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
      handle_client(newfd);
      exit(0);
    }
    close(newfd);
  }
  return 0;
}
