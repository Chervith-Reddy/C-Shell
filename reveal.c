#include "log.h"
#include "reveal.h"

int compare(const void *a, const void *b) 
{
    const char *name_a = *(const char **)a;
    const char *name_b = *(const char **)b;

    return strcmp(name_a, name_b);
}

void reveal(const char *path, int hiddenfiles, int longform) 
{
    DIR *dir;
    struct dirent *entry;

    if ((dir = opendir(path)) == NULL) 
    {
        perror("opendir");
        return;
    }

    char *file_names[1024];
    int file_count = 0;

    while ((entry = readdir(dir)) != NULL) 
    {
        if (!hiddenfiles && entry->d_name[0] == '.') 
        {
            continue;
        }
        file_names[file_count] = strdup(entry->d_name);
        file_count++;
    }

    closedir(dir);

    qsort(file_names, file_count, sizeof(char *), compare);

    for (int i = 0; i < file_count; i++) {
        char fullpath[1024];
        snprintf(fullpath, sizeof(fullpath), "%s/%s", path, file_names[i]);

        struct stat file_stat;
        if (stat(fullpath, &file_stat) == -1) 
        {
            perror("stat");
            free(file_names[i]);
            continue;
        }

        if (longform) 
        {
            print_file_info(file_stat, file_names[i]);
        } 
        else 
        {
            if (S_ISDIR(file_stat.st_mode)) 
            {
                printf(BLUE "%s\n" RESET, file_names[i]);
            } 
            else if(file_stat.st_mode & S_IXUSR) 
            {
                printf(GREEN "%s\n" RESET, file_names[i]);
            } 
            else 
            {
                printf(WHITE "%s\n" RESET, file_names[i]);
            }
        }

        free(file_names[i]);
    }
}


void print_file_info(struct stat file_stat, char *name) 
{
    printf((S_ISDIR(file_stat.st_mode)) ? "d" : "-");
    printf((file_stat.st_mode & S_IRUSR) ? "r" : "-");
    printf((file_stat.st_mode & S_IWUSR) ? "w" : "-");
    printf((file_stat.st_mode & S_IXUSR) ? "x" : "-");
    printf((file_stat.st_mode & S_IRGRP) ? "r" : "-");
    printf((file_stat.st_mode & S_IWGRP) ? "w" : "-");
    printf((file_stat.st_mode & S_IXGRP) ? "x" : "-");
    printf((file_stat.st_mode & S_IROTH) ? "r" : "-");
    printf((file_stat.st_mode & S_IWOTH) ? "w" : "-");
    printf((file_stat.st_mode & S_IXOTH) ? "x " : "- ");

    printf("%ld ", file_stat.st_nlink);

    struct passwd *pw = getpwuid(file_stat.st_uid);
    struct group *gr = getgrgid(file_stat.st_gid);
    printf("%s %s ", pw->pw_name, gr->gr_name);

    printf("%ld ", file_stat.st_size);

    char timebuf[80];
    strftime(timebuf, sizeof(timebuf), "%b %d %H:%M", localtime(&file_stat.st_mtime));
    printf("%s ", timebuf);

    if (S_ISDIR(file_stat.st_mode)) {
        printf(BLUE "%s\n" RESET, name);
    } else if (file_stat.st_mode & S_IXUSR) {
        printf(GREEN "%s\n" RESET, name);
    } else {
        printf(WHITE "%s\n" RESET, name);
    }
}

bool checkreveal(char* foreground,LOG* l,int* logflag,char* homedirec,char* currdirec,char* prevdirec,int *prevdirecflag)
{
    char* token2;
    token2 = strtok(foreground, " ");
    if(strcmp(token2,"reveal") == 0)
    {
        int hiddenfiles = 0;
        int longform = 0;
        int direcflag = 0;
        token2 = strtok(NULL," ");
        if(token2 == NULL)
        {
            reveal(currdirec,0,0);
            return true;
        }
        char presentdirec[1000];
        strcpy(presentdirec,token2);
        for(int i=0; i<strlen(token2); i++)
        {
            if(token2[i] == '-' && strlen(token2) > 1)
            {
                direcflag = 1;
            }
            if(token2[i] == 'a')
            {
                hiddenfiles = 1;
            }
            if(token2[i] == 'l')
            {
                longform = 1;
            }
        }
        if(direcflag == 1)
        {
            token2 = strtok(NULL," ");
            char newcurrdire[N];
            getcwd(newcurrdire,sizeof(newcurrdire));
            if(token2 == NULL)
            {
                reveal(newcurrdire,hiddenfiles,longform);
                return true;
            }
            if(strcmp("-",token2) == 0)
            {
                if(*prevdirecflag == 0)
                {
                    printf("Warnig: No previous directory\n");
                    return true;
                }
                reveal(prevdirec,hiddenfiles,longform);
                return true;
            }
            if(strcmp("~",token2) == 0)
            {
                reveal(homedirec,hiddenfiles,longform);
                return true;
            }
            if(strcmp(".",token2) == 0)
            {
                reveal(currdirec,hiddenfiles,longform);
                return true;
            }
            if(strcmp("..",token2) == 0)
            {
                reveal(currdirec,hiddenfiles,longform);
                return true;
            }
            if(strcmp("-",token2) == 0)
            {
                reveal(currdirec,hiddenfiles,longform);
                return true;
            }
            if(token2[0] != '/')
            {
                char temp[N];
                strcpy(temp,homedirec);
                strcat(temp,"/");
                strcat(temp,token2);
                reveal(temp,hiddenfiles,longform);
                reveal(temp,hiddenfiles,longform);
                return true;
            }
            reveal(token2,hiddenfiles,longform);
            return true;
        }
        if(direcflag == 0)
        {
            if(strcmp("-",token2) == 0)
            {
                if(*prevdirecflag == 0)
                {
                    printf("Warnig: No previous directory\n");
                    return true;
                }
                reveal(prevdirec,hiddenfiles,longform);
                return true;
            }
            if(strcmp("~",token2) == 0)
            {
                reveal(homedirec,hiddenfiles,longform);
                return true;
            }
            if(strcmp(".",token2) == 0)
            {
                reveal(currdirec,hiddenfiles,longform);
                return true;
            }
            if(strcmp("..",token2) == 0)
            {
                reveal(currdirec,hiddenfiles,longform);
                return true;
            }
            if(strcmp("-",token2) == 0)
            {
                reveal(currdirec,hiddenfiles,longform);
                return true;
            }
            if(token2[0] != '/')
            {
                char temp[N];
                strcpy(temp,homedirec);
                strcat(temp,"/");
                strcat(temp,token2);
                reveal(temp,hiddenfiles,longform);
                return  true;
            }
            reveal(token2,hiddenfiles,longform);
            return true;
        }
    }
    return false;
}
