#ifndef SERVER_H
#define SERVER_H


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <signal.h>

#define PORT "6767"
#define BACKLOG 10

void sigchld_handler(int s);
void *get_in_addr(struct sockaddr *sa);
int start_server(const char* port);
void handle_client(int fd);
#endif 
