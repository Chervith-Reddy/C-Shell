#include "activities.h"

void swap(bgprocess* a, bgprocess* b) 
{
    int temp_pid = a->pid;
    char temp_cmd[N];
    strcpy(temp_cmd, a->cmd);

    a->pid = b->pid;
    strcpy(a->cmd, b->cmd);

    b->pid = temp_pid;
    strcpy(b->cmd, temp_cmd);
}

void sortbgprocess(bghead* h) 
{
    if (h == NULL || h->head == NULL) 
    {
        return;
    }

    int swapped;
    bgprocess* current;
    bgprocess* last = NULL;

    while (swapped) 
    {
        swapped = 0;
        current = h->head;
        while (current->next != last) 
        {
            if (strcmp(current->cmd, current->next->cmd) > 0) 
            {
                swap(current, current->next);
                swapped = 1;
            }
            current = current->next;
        }
        last = current;
    } 
}

void print_bg_processes(bghead* h) 
{
    bgprocess* current = h->head;
    char path[1024], buffer[1024], state;

    sortbgprocess(h);

    while (current != NULL) 
    {
        snprintf(path, sizeof(path), "/proc/%d/stat", current->pid);
        FILE* fp = fopen(path, "r");
        if (fp == NULL) 
        {
            printf("[%d] : %s - Exited\n", current->pid, current->cmd);
            current = current->next;
            continue; 
        }

        if (fgets(buffer, sizeof(buffer), fp)) 
        {
            sscanf(buffer, "%*d %*s %c", &state);
        }
        fclose(fp);

        char* proc_state;
        if (state == 'T') 
        {
            proc_state = "Stopped";
        } 
        else 
        {
            proc_state = "Running";
        }
        printf("[%d] : %s - %s\n", current->pid, current->cmd, proc_state);
        current = current->next;
    }
}

void add_bgprocess(bghead* h, int pid, const char* cmd) 
{
    bgprocess* new_node = (bgprocess*)malloc(sizeof(bgprocess));
    new_node->pid = pid;
    strcpy(new_node->cmd, cmd);
    new_node->next = h->head;
    new_node->prev = NULL;

    if (h->head != NULL) 
    {
        h->head->prev = new_node;
    }
    h->head = new_node;
}

