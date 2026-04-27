#include "seek.h"
 
void seek(char* target,char* directory,int e,int f,int d,int* num,int *filefound,int *dirfound,char* paths)
{
    DIR *dir;
    struct dirent *entry;

    if ((dir = opendir(directory)) == NULL) {
        perror("opendir");
        return;
    }

    while((entry = readdir(dir)) != NULL)
    {

        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) 
        {
            continue;
        }

        char fullpath[1024];
        snprintf(fullpath, sizeof(fullpath), "%s/%s", directory, entry->d_name);

        struct stat file_stat;
        stat(fullpath, &file_stat) ;
    

        if (S_ISDIR(file_stat.st_mode))
        {
            if(strncmp(entry->d_name,target,strlen(target)) == 0 && d == 1)
            {
                (*num)++;
                printf(BLUE "%s\n" RESET, fullpath);
                strcpy(paths,fullpath);
                (*dirfound)++;  
            }
            seek(target,fullpath,e,f,d,num,filefound,dirfound,paths);
        }
        else
        {
            if(strncmp(entry->d_name,target,strlen(target)) == 0 && f == 1)
            {
                (*num)++;
                printf(GREEN "%s\n" RESET, fullpath);
                strcpy(paths,fullpath);
                (*filefound)++;
            }
        } 
    }
    closedir(dir);
}

bool checkseek(char* foreground,char* homedirec)
{

    int f = 0, e = 0;
    int d = 0; 
    int filefound = 0;
    int dirfound = 0;   
    for(int i=0; i<strlen(foreground); i++)
    {
        if(foreground[i] == '-')
        {
            if(i+1 < strlen(foreground))
            {
                if(foreground[i+1] == 'f')
                {
                    f = 1;
                }
                if(foreground[i+1] == 'd')
                {
                    d = 1;
                }
                if(foreground[i+1] == 'e')
                {
                    e = 1;
                }
            }
        }
    }
    char target[N];
    int num=0;
    char path[N];
    char currdirec[N];
    getcwd(currdirec,sizeof(currdirec));
    char* token2;
    token2 = strtok(foreground," ");
    if(strcmp("seek",token2) == 0)
    {
       token2 = strtok(NULL," ");
       if(token2[0] == '-')
       {
           token2 = strtok(NULL," ");
       }
       if(token2[0] == '-')
       {
           token2 = strtok(NULL," ");
       }
       strcpy(target,token2);
       if(f == 1 && d == 1)
       {
        printf("Invalid flags!\n");
        return true;
       }
       if(f == 0 && d == 0)
       {
            f = 1;
            d = 1;
       }
       seek(target,currdirec,e,f,d,&num,&filefound,&dirfound,path);
       if(e == 1 && num == 1)
       {
            if (filefound == 1) 
            {
                FILE *fp = fopen(path, "r");
                if (fp) 
                {
                    char buffer[1024];
                    while (fgets(buffer, sizeof(buffer), fp) != NULL) 
                    {
                        printf("%s", buffer);
                    }
                    fclose(fp);
                } 
                else 
                {
                    perror("fopen");
                }
            } 
            else if (dirfound == 1) 
            {
                chdir(path);
            } 
            else 
            {
                printf("No match found!\n");
            }
       }
        return true;
    }
    return false;
} 