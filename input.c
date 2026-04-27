#include "input.h"
#include "lib.h"

void execforeground(char **foreground,char* homedirec,char* currdirec,LOG* l,int* logflag,char* prevdirec,int *prevdirecflag,char** nextprompt,int *timetaken,bghead* h,int semicolon)
{
    char tempforeground[N];
    int inputchange = 0;
    int originalstdin;
    int originalstdout;
    int originalstderr;
    for(int i=0; i<semicolon; i++)
    {
        strcpy(tempforeground,foreground[i]);
        if(strstr(tempforeground,"|"))
        {
            pipes(tempforeground,homedirec,currdirec,l,logflag,prevdirec,prevdirecflag,nextprompt,timetaken,h);
            continue;
        }
        originalstdin = dup(STDIN_FILENO);
        originalstdout = dup(STDOUT_FILENO);
        originalstderr = dup(STDERR_FILENO);
        checkinput(foreground[i],&inputchange);
        if(inputchange == 2)
        {
            printf("No file is given\n");
        }
        *nextprompt = NULL;
        strcpy(tempforeground,foreground[i]);
        if(strcmp("activities",tempforeground) == 0)
        {
            print_bg_processes(h);
            continue;
        }
        strcpy(tempforeground,foreground[i]);
        if(checkneonate(tempforeground))
        {
            getchar();
            continue;
        }
        strcpy(tempforeground,foreground[i]);
        if(checkhop(tempforeground,homedirec,currdirec,prevdirec,prevdirecflag))
        {
            continue;
        }
        strcpy(tempforeground,foreground[i]);
        if(checkbg(tempforeground))
        {
            continue;
        }
        strcpy(tempforeground,foreground[i]);
        if(checkfg(tempforeground))
        {
            continue;
        }
        strcpy(tempforeground,foreground[i]);
        if(checkiMAn(tempforeground))
        {
            continue;
        }
        strcpy(tempforeground,foreground[i]);
        if(checkping(tempforeground)) 
        {
            continue;
        }
        strcpy(tempforeground,foreground[i]);
        if(checklog(tempforeground,l,logflag,homedirec,currdirec,prevdirec,prevdirecflag,nextprompt,timetaken)) 
        {
            continue;
        }
        strcpy(tempforeground,foreground[i]);
        if(checkreveal(tempforeground,l,logflag,homedirec,currdirec,prevdirec,prevdirecflag)) 
        {
            continue;
        }
        strcpy(tempforeground,foreground[i]);
        if(checkproclore(tempforeground)) 
        {
            continue;
        }
        strcpy(tempforeground,foreground[i]);
        if(checkseek(tempforeground,homedirec)) 
        {
            continue;
        }
        strcpy(tempforeground,foreground[i]);
        if(foregroundfunc(tempforeground,nextprompt,timetaken))
        {

        }
    }
    if(inputchange == 1)
    {
        dup2(originalstdin, STDIN_FILENO);
        dup2(originalstdout, STDOUT_FILENO);
        dup2(originalstderr, STDERR_FILENO);
    }
}