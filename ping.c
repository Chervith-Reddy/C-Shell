#include "ping.h"

void sigctrlz_handle() 
{
    if (forepid > 0) {
        if (kill(forepid, SIGTSTP) == 0) 
        {
            int status;
            bgprocess* new_process = (bgprocess*)malloc(sizeof(bgprocess));
            new_process->pid = forepid;
            new_process->next = h->head;
            h->head = new_process;
        } else {
            perror("kill");
        }
        printf("\n");
        forepid = -1;
    } else {
        printf("No foreground process group is running.\n");
    }
}

void sigctrlc_handle(int sig)
{
   if(forepid > 0)
   {
        kill(forepid, SIGINT);
   }
}

void pingprocess(int pid, int signal) 
{
    int signall = signal % 32;

    if(kill(pid, signall) == 0) 
    {
        printf("Sent signal %d to process with pid %d\n", signall, pid);
    } 
    else 
    {
        if(errno == ESRCH) 
        {
            printf("No such process found\n");
        } 
    }
}

bool checkping(char* command)
{
    char* token = strtok(command," ");
    if(strcmp("ping",token) == 0)
    {
        token = strtok(NULL," ");
        int pid = atoi(token);
        token = strtok(NULL," ");
        int signal = atoi(token);
        pingprocess(pid,signal);
        return true;
    }
    return false;
}
