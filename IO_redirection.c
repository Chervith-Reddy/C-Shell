#include "IO_redirection.h"

char* extract_command(char* command,int *inputchange) 
{
    int flag = 0;
    for(int i=0; i<strlen(command); i++)
    {
        if(command[i] == '<')
        {
            flag = 1;
            break;
        }
        if(command[i] == '>')
        {
            flag = 2;
            
        }
        if(command[i] == '>' && i+1 < strlen(command) && command[i+1] == '>')
        {
            flag = 3;
            break;
        }
        if(flag == 2)
        break;
    }
    if(flag == 1)
    {
        char* token = strtok(command,"<");
        if(token == NULL)
        {
            (*inputchange) = 2;
        }
        return token;
    }
    if(flag == 2)
    {
        char* token = strtok(command,">");
        if(token == NULL)
        {
            (*inputchange) = 2;
        }
        return token;
    }
    if(flag == 3)
    {
        char* token = strtok(command,">>");
        if(token == NULL)
        {
            (*inputchange) = 2;
        }
        return token;
    }
    return NULL;
}

char* checkinput(char* command,int *inputflag) 
{
    char *inputredir = strstr(command, "<");
    char *outputredir = strstr(command, ">>");
    char *singleoutputredir = strstr(command, ">");
    
    int input_fd = -1;
    int output_fd = -1;

    if (inputredir != NULL) 
    {
        (*inputflag) = 1;
        char* input_file = strtok(inputredir + 1, " ");
        if (access(input_file, F_OK) != 0) 
        {
            fprintf(stderr, "No such input file found!\n");
            return NULL;
        }
        input_fd = open(input_file, O_RDONLY);
        if (input_fd < 0) 
        {
            perror("Error opening input file");
            return NULL;
        }
        dup2(input_fd, STDIN_FILENO);
        close(input_fd);
    }

    if (outputredir != NULL) 
    {
        (*inputflag) = 1;
        char* output_file = strtok(outputredir + 2, " ");
        output_fd = open(output_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
        if (output_fd < 0) 
        {
            perror("Error opening output file");
            return NULL;
        }
        dup2(output_fd, STDOUT_FILENO);
        close(output_fd);
    }
    else if (singleoutputredir != NULL && outputredir == NULL) 
    {
        (*inputflag) = 1;
        char* output_file = strtok(singleoutputredir + 1, " ");
        output_fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (output_fd < 0) 
        {
            perror("Error opening output file");
            return NULL;
        }
        dup2(output_fd, STDOUT_FILENO);
        close(output_fd);
    }
    return extract_command(command,inputflag);
}
