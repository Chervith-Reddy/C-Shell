#include "fgbg.h"

bool bring_to_foreground(int pid) 
{
    bgprocess* temp = h->head;
    bgprocess* prev = NULL;
    while (temp != NULL) 
    {
        if (temp->pid == pid) 
        {
            printf("Bringing process %d (%s) to foreground.\n", pid, temp->cmd);

            kill(pid, SIGCONT);

            tcsetpgrp(STDIN_FILENO, pid);

            forepid = pid;  
            int status;
            waitpid(pid, &status, WUNTRACED);

            tcsetpgrp(STDIN_FILENO, getpgrp());

            if (WIFEXITED(status) || WIFSIGNALED(status)) 
            {
                if (prev == NULL) 
                {
                    h->head = temp->next;
                } 
                else 
                {
                    prev->next = temp->next;
                }
                free(temp);  
            }

            forepid = -1;  
            return true;
        }
        prev = temp;
        temp = temp->next;
    }

    printf("No such process found.\n");
    return false;
}

void startbackgroundprocess(int pid)
{
    bgprocess* temp = h->head;
    while(temp != NULL)
    {
        if(temp->pid == pid)
        {
            if (kill(pid, SIGCONT) == 0) 
            {
                printf("Process with %d ID has been resumed in the background.\n", pid);
            } 
            else 
            {
                perror("kill");
            }
            return;
        }
    }
    printf("No such process found\n");
    return;
}

bool checkbg(char* command)
{
    char* token = strtok(command," ");
    if(strcmp("bg",token) == 0)
    {
        token = strtok(NULL," ");
        int pid = atoi(token);
        startbackgroundprocess(pid);
        return true;
    }
    return false;
}

bool checkfg(char* command)
{
    char* token = strtok(command," ");
    if(strcmp("fg",token) == 0)
    {
        token = strtok(NULL," ");
        int pid = atoi(token);
        bring_to_foreground(pid);
        return true;
    }
    return false;
}