#include "lib.h"

void execute_pipe_commands(char** pipecommands, char* homedirec, char* currdirec, LOG* l, int* logflag, char* prevdirec, int* prevdirecflag, char** nextprompt, int* timetaken, bghead* h, int count) 
{
    int fd[2];
    int input_fd = 0;  
    pid_t pid;
    
    for (int i = 0; i < count; i++) 
    {
        if (i < count - 1) 
        {
            pipe(fd);  
        }
        pid = fork(); 
        if (pid == 0) 
        {  
            dup2(input_fd, STDIN_FILENO);  
            if (i < count - 1) {
                dup2(fd[1], STDOUT_FILENO); 
            }
            close(fd[0]);  

            execforeground(&pipecommands[i], homedirec, currdirec, l, logflag, prevdirec, prevdirecflag, nextprompt, timetaken, h, 1);
            exit(0);  
        } 
        else if(pid > 0) 
        {  
            wait(NULL);  
            close(fd[1]);  
            input_fd = fd[0];  
        } 
        else 
        {
            perror("fork failed");
            exit(1);
        }
    }
}


char* trim_spaces(char* str) 
{
    while (*str == ' ') str++;
    
    char* end = str + strlen(str) - 1;
    while (end > str && *end == ' ') end--;

    *(end + 1) = '\0';
    return str;
}

bool pipes(char* command, char* homedirec, char* currdirec, LOG* l, int* logflag, char* prevdirec, int* prevdirecflag, char** nextprompt, int* timetaken, bghead* h) {
    char* pipecommands[N];  
    int count = 0;
    int len = strlen(command);
    char temp_command[N];

    strcpy(temp_command, command);

    char* start = temp_command;
    for (int i = 0; i <= len; i++) {
        if (temp_command[i] == '|' || temp_command[i] == '\0') 
        {
            temp_command[i] = '\0';  

            char* trimmed_command = trim_spaces(start);
            if (strlen(trimmed_command) == 0) {
                printf("Invalid use of pipe\n");
                return true;
            }

            pipecommands[count++] = trimmed_command;

            start = &temp_command[i + 1];
        }
    }

    if (count < 2) 
    {
        printf("Invalid use of pipe\n");
        return true;
    }

    execute_pipe_commands(pipecommands, homedirec, currdirec, l, logflag, prevdirec, prevdirecflag, nextprompt, timetaken, h, count);
    return true;
}
