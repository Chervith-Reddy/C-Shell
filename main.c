#include "lib.h"
#define N 2048

bghead* h;
int forepid;

void split(char* command,char* dupcommand,char **foreground,char** background,char* homedirec,char* currdirec,LOG* l,int* logflag,char* prevdirec,int *prevdirecflag,char** nextprompt,int *timetaken,bghead* h)
{
    int semicolon = 1;
    int and = 0;

    if(command[strlen(command)-2] == '&')
    {
        semicolon--;
    }

    for(int i=0; i<= strlen(command); i++)
    {
        if(command[i] == ';')
        {
            semicolon++;
        }
        if(command[i] == '&')
        {
            and++;
        }
    }        

    foreground = (char **)malloc(semicolon * sizeof(char *));
    background = (char **)malloc(and * sizeof(char *));

    for (int i = 0; i < semicolon; i++) 
    {
        foreground[i]  = (char *)malloc(N * sizeof(char));
    }
    for (int i = 0; i < and; i++) 
    {
        background[i]  = (char *)malloc(N * sizeof(char));
    }

    char *token;
    token = strtok(command, ";&");
    char* currpos = dupcommand;

    int isemicolon = 0;
    int iand = 0;

    while (token != NULL) 
    {
        if(strcmp(token,"\n") == 0)
        {
            token = strtok(NULL, ";&"); 
            continue;
        }

        currpos += strlen(token);

        if(*currpos == '&')
        {
            strcpy(background[iand],token);
            iand++;
        }
        else 
        {
            if(*currpos == '\0')
            {
                int x = strlen(token);
                token[x-1] = '\0';
            }
            strcpy(foreground[isemicolon],token);
            isemicolon++;
        }
        currpos++;
        token = strtok(NULL, ";&"); 
    }
    execforeground(foreground,homedirec,currdirec,l,logflag,prevdirec,prevdirecflag,nextprompt,timetaken,h,semicolon);
    execbackground(background,and,h);
}

void push_foreground_to_background() {
    if (forepid > 0) {
        if (kill(forepid, SIGTSTP) == 0) 
        {
            int status;
            bgprocess* new_process = (bgprocess*)malloc(sizeof(bgprocess));
            new_process->pid = forepid;
            new_process->next = h->head;
            h->head = new_process;
        } else 
        {
            perror("kill");
        }
        printf("\n");
        forepid = -1;
    } 
    else 
    {
        printf("No foreground process group is running.\n");
    }
}



int main()
{
    char username[N];
    int uid = getuid();
    struct passwd *un = getpwuid(uid);
    if(un == NULL)
    {
        perror("username");
    }
    strcpy(username,un->pw_name);
    struct utsname sysname;
    if (uname(&sysname) != 0) {
        perror("uname");
        return 1;
    }

    char homedirec[N];
    getcwd(homedirec,sizeof(homedirec));
    char prevdirec[N];
    strcpy(prevdirec,homedirec);

    int logflag = 0;
    int prevdirecflag = 0;
        
    LOG* l = malloc(sizeof(LOG));
    l->head = l->tail = NULL;
    l->size = 0;

    h = malloc(sizeof(bghead));
    h->head = NULL;

    char logdirec[N];
    strcpy(logdirec,homedirec);
    strcat(logdirec,"/log.txt");
    FILE *fileptr = fopen(logdirec, "a");
    fclose(fileptr);
    readfromfile(l,homedirec);
    int logstart = 0;
    char prevcommand[N];
    if(l->tail != NULL)
    {
        strcpy(prevcommand,l->tail->logcommand);
        logstart = 1;
    }
    int timetaken = 0;
    char *npromt = NULL;
    char** nextprompt = &npromt;
    while(1)
    {
        signal(SIGTSTP,sigctrlz_handle);
        signal(SIGINT,sigctrlc_handle);
        forepid = -1;
        signal(SIGCHLD, sigchld_handler);
        logflag = 0;
        char currdirec[N];
        getcwd(currdirec,sizeof(currdirec));
        display(username,sysname,currdirec,homedirec,nextprompt,&timetaken);
        timetaken = 0;
        char command[N];
        fgets(command,sizeof(command),stdin);
        if(feof(stdin))
        {
            bgprocess* temp = h->head;
            while(temp != NULL)
            {
                if(temp->pid > 0)
                kill(temp->pid,SIGTERM);
                temp = temp->next;
            }
            printf("\n");
            return 0;
        }
        char dupcommand[N];
        strcpy(dupcommand,command);

        char** foreground;
        char** background;

        split(command,dupcommand,foreground,background,homedirec,currdirec,l,&logflag,prevdirec,&prevdirecflag,nextprompt,&timetaken,h);

        if(logflag == 0)
        {
            dupcommand[strlen(dupcommand)-1] = '\0';
            if(logstart == 1 && strcmp(prevcommand,dupcommand) != 0)
            {
                l->head = addtolog(l,dupcommand);
                writetofile(l,homedirec); 
            }
            if(logstart == 0)
            {
                l->head = addtolog(l,dupcommand);
                writetofile(l,homedirec); 
            }
        } 
        strcpy(prevcommand,command);
    }
}