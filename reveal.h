#ifndef reveal_h
#define reveal_h

#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>
#include <stdbool.h>

#define BLUE  "\x1b[34m"
#define GREEN "\x1b[32m"
#define WHITE "\x1b[37m"
#define RESET "\x1b[0m"


void reveal(const char *path, int hiddenfile, int longform);
void print_file_info(struct stat file_stat, char *name);
int compare(const void *a, const void *b);
bool checkreveal(char* foreground,LOG* l,int* logflag,char* homedirec,char* currdirec,char* prevdirec,int *prevdirecflag);

#endif