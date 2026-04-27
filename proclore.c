#include "proclore.h"

void proclore(int pid) 
{
    char path[1024];
    char buffer[1024];
    FILE *fp;

    snprintf(path, sizeof(path), "/proc/%d/status", pid);

    fp = fopen(path, "r");
    if (fp == NULL) 
    {
        perror("Failed to open status file");
        return;
    }

    char process_state[3] = "";  
    int process_group_id = -1;
    char virtual_memory[32] = "";  

   
    while (fgets(buffer, sizeof(buffer), fp)) 
    {
        if (strncmp(buffer, "Pid:", 4) == 0) 
        {
            printf("pid : %s", buffer + 5);
        } 
        else if 
        (strncmp(buffer, "State:", 6) == 0) 
        {
            strncpy(process_state, buffer + 7, 2);  
        } 
        else if (strncmp(buffer, "VmSize:", 7) == 0) 
        {
            strncpy(virtual_memory, buffer + 8, sizeof(virtual_memory) - 1);
        } 
        else if (strncmp(buffer, "Tgid:", 5) == 0) 
        {
            process_group_id = atoi(buffer + 6);  
        }
    }

    fclose(fp);

    char foreground_indicator = ' ';
    if (process_group_id == tcgetpgrp(STDIN_FILENO)) 
    {
        foreground_indicator = '+';
    }

    printf("process status : %s%c\n", process_state, foreground_indicator);
    printf("Process Group : %d\n", process_group_id);
    printf("Virtual memory : %s", virtual_memory);

    snprintf(path, sizeof(path), "/proc/%d/exe", pid);
    int len = readlink(path, buffer, sizeof(buffer) - 1);
    if (len != -1) 
    {
        buffer[len] = '\0';
        printf("Executable path : %s\n", buffer);
    } 
    else 
    {
        perror("Failed to get executable path");
    }
}

bool checkproclore(char* foreground)
{
    char* token2;
    token2 = strtok(foreground," ");
    if(strcmp(token2,"proclore") == 0)
    {
        int pid;
        token2 = strtok(NULL," ");
        if(token2 == NULL)
        {
           pid = getpid();
           proclore(pid);
           return true;
        }
        else
        {
            pid = atoi(token2);
            proclore(pid);
            return true;
        }
        return true;
    }
    return false;
}