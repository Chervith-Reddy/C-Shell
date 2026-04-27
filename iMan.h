#ifndef iMan
#define iMan

#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 80
#define BUFFER_SIZE 8192
#define PATH_SIZE 1024

void fetch_man_page(const char* command);
bool checkiMAn(char* command);

#endif