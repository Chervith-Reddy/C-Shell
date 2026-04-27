#include "display.h"

void display(char *username, struct utsname sysname, char *currdirec, char *homedirec,char** nextprompt,int *timetaken)
{
    printf("\033[1;34m");
    printf("<%s@", username);
    printf("%s:", sysname.nodename);
    if (strcmp(homedirec, currdirec) == 0)
    {
        printf("~");
    }
    else if (strncmp(homedirec, currdirec, strlen(homedirec)) == 0)
    {
        printf("~%s", &(currdirec[strlen(homedirec)]));
    }
    else
    {
        printf("%s", currdirec);
    }
    if(*nextprompt != NULL)
    {
        printf(" %s> ", *nextprompt);
    }
    else
    {
        printf("> ");
    }
    printf("\033[0m");
}