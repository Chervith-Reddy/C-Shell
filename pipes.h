#ifndef pipes_h
#define pipes_h

#include "lib.h"

bool pipes(char* command,char* homedirec,char* currdirec,LOG* l,int* logflag,char* prevdirec,int *prevdirecflag,char** nextprompt,int *timetaken,bghead* h);

#endif