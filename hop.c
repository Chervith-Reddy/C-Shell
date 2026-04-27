#include "hop.h"

bool checkhop(char* foreground,char* homedirec,char* currdirec,char* prevdirec,int *prevdirecflag)
{
    char tempcmd[N];
    strcpy(tempcmd,foreground);
    char* token = strtok(tempcmd," ");
    if(strcmp(token,"hop") == 0)
    {
        token = strtok(NULL," ");
        if(token == NULL)
        {
            if (chdir(homedirec) != 0) 
            {
                perror("chdir");  
            }
            return true;
        }
    }
    char* token2;
    token2 = strtok(foreground, " ");
    if(strcmp(token2,"hop") == 0)
    {
        char newtoken2[N];
        token2 = strtok(NULL, " ");
        while(token2 != NULL)
        {
            if(strcmp(token2,"-") == 0)
            {
                if(*prevdirecflag == 1)
                {
                    strcpy(newtoken2,prevdirec);
                }
                else
                {
                    printf("Warning: No previous directory\n");
                    return true;
                }
            }
            else if(strncmp(token2,"~",1) == 0)
            {
                strcpy(newtoken2,homedirec);
                strcat(newtoken2,&(token2[1]));
            }
            else if(strncmp(token2,"home",4) == 0)
            {
                strcpy(newtoken2,homedirec);
                strcat(newtoken2,&(token2[4]));
            }
            else
            {
                strcpy(newtoken2,token2);
            }
            int flag = 0;
            char tempdirec[N];
            strcpy(tempdirec,currdirec);
            if (chdir(newtoken2) != 0) 
            {
                perror("chdir");  
                flag = 1;
            }
            else
            {
                char str[N]; 
                getcwd(str,sizeof(str));
                printf("%s\n", str);
            }
            if(flag == 0)
            {
                *prevdirecflag = 1;
                strcpy(prevdirec,tempdirec);
            }
            token2 = strtok(NULL, " ");
        }
        return true;
    }
    return false;
}