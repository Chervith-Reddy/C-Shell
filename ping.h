#ifndef ping_h
#define ping_h

#include "log.h"
#include <errno.h>


bool checkping(char* command);
void pingprocess(int pid, int signal_number);
void sigctrlc_handle(int sig);
void sigctrlz_handle();

#endif