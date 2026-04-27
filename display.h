#ifndef display_h
#define display_h

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include <time.h>
#include <pwd.h>
#include <signal.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/stat.h>
#define N 2048

void display(char* username,struct utsname sysname,char* currdiec,char* homedirec,char** nextprompt,int *timetaken);

#endif