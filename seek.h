#ifndef seek_h
#define seek_h


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdbool.h>
#include "log.h"
#define BLUE  "\x1b[34m"
#define GREEN "\x1b[32m"
#define WHITE "\x1b[37m"
#define RESET "\x1b[0m"


void seek(char* target,char* directory,int e,int f,int d,int* num,int *filefound,int* dirfound,char* paths);
bool checkseek(char* foreground,char* homedirec);

#endif