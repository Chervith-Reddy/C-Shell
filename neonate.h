#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <dirent.h>
#include <sys/stat.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <sys/select.h>
#include <termios.h>
#include "log.h"

#define PROC_DIR "/proc"

int is_numeric(char *str);
void get_most_recent_process();
void set_noncanonical_mode(struct termios *old_termios);
void restore_terminal_mode(struct termios *old_termios);
int checkforx();
bool checkneonate(char* command);

