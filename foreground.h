#ifndef foreground_h
#define foreground_h

#include "log.h"

typedef struct bgprocess{
    int pid;
    char cmd[N];
    struct bgprocess* prev;
    struct bgprocess* next;
}bgprocess;

typedef struct bghead{
    bgprocess* head;
} bghead;

extern bghead* h;
extern int forepid ;

bool foregroundfunc(char *foreground, char **nextprompt,int *timetaken);
void sigchld_handler(int sig);
void execbackground(char** background,int and,bghead* h);
void addbgprocess(bghead* h,int pid,char* background);
char* removeprocess(bghead* h, int pid);
void print_bg_processes(bghead* h);

#endif