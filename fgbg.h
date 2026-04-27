#ifndef fgbh_h
#define fgbh_h

#include "log.h"

bool checkbg(char* command);
bool checkfg(char* command);
void startbackgroundprocess(int pid);
bool bring_to_foreground(int pid);

#endif