#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h> 
#include <string.h>
#include "includes/http.h"

void handle_client(int fd) {
  char buf[4096];
  int bytes = recv(fd, buf, sizeof(buf) - 1, 0);
  if (bytes < 0) {
    close(fd);
    return;
  }
  // Add nul term
  buf[bytes] = '\0';
  char *method = strtok(buf, " ");
  // Remember that passing NULL to strtok uses the static ptr from *method yes yes
  char *path = strtok(NULL, " ");
  if (method == NULL || path == NULL) {
    close(fd);
    return;
  } 
  char file_path[512];
  if (strcmp(path, "/") == 0) {
    strcpy(file_path, "public/index.html");
  } else {
    snprintf(file_path, sizeof(file_path), "public%s", path);
  }

  // format http response
  int status_code = 200;
  const char *status = "OK";
  
  FILE *file = fopen(file_path, "rb");
  
  if (file == NULL) {
    status_code = 404;
    status = "Not found";
    file = fopen("public/404.html", "rb");
  }
  char header[1024];
  int header_len = snprintf(header, sizeof(header), 
      "HTTP/1.0 %d %s\r\n"
      "Content-Type: text/html\r\n"
      "\r\n", status_code, status
  );
  if (send(fd, header, header_len, 0) == -1) perror("send");

  char body[4096];
  size_t bytes_read;
  while ((bytes_read = fread(body, 1, sizeof(body), file)) > 0) {
    if (send(fd, body, bytes_read, 0) == -1) {
      perror("send");
      break;
    }
  }
  fclose(file);
}
