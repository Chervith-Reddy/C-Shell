#include "log.h"
#include "lib.h"

void writetofile(LOG* l,char* homedirec)
{
    char tempdirec[N];
    strcpy(tempdirec,homedirec);
    strcat(tempdirec,"/log.txt");
    FILE *fileptr = fopen(tempdirec, "w");

    Node* temp = l->head;
    for (int i = 0; i < l->size && temp != NULL; i++) 
    {
        fprintf(fileptr, "%s\n", temp->logcommand);
        temp = temp->next;
    }

    fclose(fileptr);
}

void readfromfile(LOG* l,char* homedirec)
{
    char tempdirec[N];
    strcpy(tempdirec,homedirec);
    strcat(tempdirec,"/log.txt");
    FILE *fileptr = fopen(tempdirec, "r");

    char buffer[N];
    while (fgets(buffer, sizeof(buffer), fileptr) != NULL) 
    { 
        if(buffer[strlen(buffer)-1]=='\n')
        buffer[strlen(buffer)-1] = '\0';
        l->head = addtolog(l, buffer);
        l->size++;
    }
    fclose(fileptr);
}


Node* addtolog(LOG* l,char* command)
{
    Node* newnode = malloc(sizeof(Node));
    strcpy(newnode->logcommand,command);
    newnode->next = NULL;
    newnode->prev = NULL;
    if(l->size == 0)
    {
        l->head = newnode;
        l->tail = newnode;
        l->size++;
        return l->head;
    }
    if(l->size < 15)
    {
        l->tail->next = newnode;
        newnode->prev = l->tail;
        l->tail = newnode;
        l->size++;
        return l->head;
    }
    Node* temp = l->head;
    l->head = l->head->next;
    l->head->prev = NULL;
    l->tail->next = newnode;
    newnode->prev = l->tail;
    l->tail = newnode;
    free(temp);
    return l->head;
}

void print(LOG* l)
{
    Node* temp = l->head;
    for(int i=0; i<l->size && temp != NULL; i++ )
    {
        printf("%s\n", temp->logcommand);
        temp = temp->next;
    }
    return;
}

bool checklog(char* foreground,LOG* l,int* logflag,char* homedirec,char* currdirec,char* prevdirec,int *prevdirecflag, char **nextprompt,int *timetaken)
{
    char* token2;
    token2 = strtok(foreground, " ");
    if(token2 != NULL && strcmp("log",token2) == 0)
    {
        *logflag = 1;
        token2 = strtok(NULL," ");
        if(token2 == NULL)
        {
            print(l);
            return true;
        }
        if(strcmp("purge",token2) == 0)
        {
            char tempdirec[N];
            strcpy(tempdirec,homedirec);
            strcat(tempdirec,"/log.txt");
            FILE* fileptr = fopen(tempdirec, "w");
            Node* temp;
            while(l->head != NULL)
            {
                temp = l->head;
                l->head = l->head->next;
                free(temp);
            }
            l->head = l->tail = NULL;
            l->size = 0;
            fclose(fileptr);
            return true;
        }
        if(strcmp("execute",token2) == 0)
        {
            token2 = strtok(NULL," ");
            int num = atoi(token2);
            Node* temp = l->tail;
            while(num > 1)
            {
                temp = temp->prev;
                num--;
            }
            char *tempforeground = malloc(sizeof(char)*N);
            strcpy(tempforeground,temp->logcommand);
            execforeground(&tempforeground,homedirec,currdirec,l,logflag,prevdirec,prevdirecflag,nextprompt,timetaken,h,1);
            free(tempforeground);
        }
        return true;
    }
    return false;
}
