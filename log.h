#ifndef log_h
#define log_h

#include "display.h"
#include "hop.h"
#include "seek.h"
#include "proclore.h"
#include "foreground.h"
#define N 2048

typedef struct Node{
    char logcommand[N];
    struct Node* prev;
    struct Node* next;
}Node;

typedef struct LOG{
    int size;
    Node* head;
    Node* tail;
}LOG;

void writetofile(LOG* l,char* homedirec);
void readfromfile(LOG* l,char* homedirec);
Node* addtolog(LOG* l,char* command);
void print(LOG* l);
bool checklog(char* foreground,LOG* l,int* logflag,char* homedirec,char* currdirec,char* prevdirec,int *prevdirecflag, char **nextprompt,int *timetaken);

#endif