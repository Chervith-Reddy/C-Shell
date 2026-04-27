#include "foreground.h"

bool foregroundfunc(char *foreground, char **nextprompt,int *timetaken)
{
    char temp[N];
    strcpy(temp,foreground);
    char *args[100];
    int i = 0;
    char *token = strtok(foreground, " ");
    while (token != NULL)
    {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL;
    int pid = fork();
    if (pid == 0)
    {
        execvp(args[0], args);
        perror("execvp failed");
        exit(EXIT_FAILURE);
    }
    else if (pid > 0)
    {
        forepid = pid;
        time_t starttime = time(NULL);
        int status;
        waitpid(pid, &status,  WUNTRACED);
        time_t endtime = time(NULL);
        *timetaken = (int)(endtime - starttime); 
        if (*timetaken > 2)
        {
            *nextprompt = malloc(sizeof(char)*N);
            strcpy(*nextprompt,temp);
        }
        else 
        {
            *nextprompt = NULL;
        }
    }
    return true;
}

void sigchld_handler(int sig) {
    int status;
    pid_t pid;
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        if (WIFEXITED(status)) 
        {
            printf("%s exited normally (%d)\n", removeprocess(h,pid),pid);
        } 
        else if (WIFSIGNALED(status)) 
        {
            printf("%s terminated by signal (%d)\n", removeprocess(h,pid),pid);
        }
    }
}

void addbgprocess(bghead* h,int pid,char* background)
{
    bgprocess* newnode = malloc(sizeof(bgprocess));
    newnode->next = NULL;
    newnode->prev = NULL;
    newnode->pid = pid;
    strcpy(newnode->cmd,background);
    if(h->head == NULL)
    {
        h->head = newnode;
        return;
    }
    newnode->next = h->head;
    h->head->prev = newnode;
    h->head = newnode;
    return;
}

char* removeprocess(bghead* h, int pid) {
    if (h->head == NULL) 
    {
        return NULL;  
    }

    bgprocess* temp = h->head;

    while(temp != NULL) 
    {
        if(temp->pid == pid) 
        {   
            char* cmd = malloc(sizeof(char) * N); 
            strcpy(cmd, temp->cmd);  
            if(temp == h->head) 
            {
                h->head = temp->next;  
                if(h->head != NULL) 
                {
                    h->head->prev = NULL;  
                }
            } 
            else 
            {
                if(temp->prev != NULL) 
                {
                    temp->prev->next = temp->next;
                }
                if(temp->next != NULL) 
                {
                    temp->next->prev = temp->prev;
                }
            }            
            free(temp);
            return cmd;  
        }
        temp = temp->next; 
    }
    return NULL;
}




void execbackground(char** background,int and,bghead* h)
{
    for(int i=0; i<and; i++)
    {
        char tempcommand[N];
        strcpy(tempcommand,background[i]);
        // printf("%s", background[i]);
        int pid = fork();
        if (pid == 0) 
        {
            char *argv[256];
            int argc = 0;
            char *token = strtok(tempcommand, " ");
            while (token != NULL) 
            {
                argv[argc++] = token;
                token = strtok(NULL, " ");
            }
            argv[argc] = NULL;
            execvp(argv[0], argv);
            perror("execvp");  
            exit(EXIT_FAILURE);
        } 
        else if(pid > 0) 
        {

            strcpy(tempcommand,background[i]);
            char *token2 = strtok(tempcommand, " ");
            addbgprocess(h,pid,token2);
            printf("%d\n", pid);
        } 
        else 
        {
            perror("fork");
        }
    }
}