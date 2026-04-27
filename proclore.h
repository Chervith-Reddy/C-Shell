#ifndef proclore_h
#define proclore_h

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <limits.h>
#include <string.h>
#include <termios.h>
#include "log.h"

void proclore(int pid);
bool checkproclore(char* foreground);

#endif