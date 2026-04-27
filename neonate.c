#include "neonate.h"

int is_numeric(char *str) 
{
    for (int i = 0; i < strlen(str); i++) 
    {
        if (!isdigit(str[i])) 
        {
            return 0;
        }
    }
    return 1;
}

void get_most_recent_process() {
    DIR *dir;
    struct dirent *entry;
    struct stat proc_stat;
    char path[512]; 
    time_t latest_time = 0;
    char latest_process[256] = "";

    dir = opendir(PROC_DIR);
    if (!dir) {
        perror("Failed to open /proc directory");
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        if (is_numeric(entry->d_name)) {
            snprintf(path, sizeof(path), PROC_DIR "/%.250s", entry->d_name);

            if (stat(path, &proc_stat) == 0) {
                if (proc_stat.st_mtime > latest_time) {
                    latest_time = proc_stat.st_mtime;
                    snprintf(latest_process, sizeof(latest_process), "%s", entry->d_name);
                }
            }
        }
    }

    closedir(dir);

    if (strlen(latest_process) > 0) {
        printf("Most recently created process: PID %s\n", latest_process);
    } else {
        printf("No processes found.\n");
    }
}

void set_noncanonical_mode(struct termios *old_termios) {
    struct termios new_termios;

    tcgetattr(STDIN_FILENO, old_termios);

    new_termios = *old_termios;

    new_termios.c_lflag &= ~(ICANON | ECHO); 
    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);
}

void restore_terminal_mode(struct termios *old_termios) {
    tcsetattr(STDIN_FILENO, TCSANOW, old_termios);
}

int checkforx() {
    struct timeval tv = {0, 0}; 
    fd_set fds;

    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);

    if (select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv) > 0) {
        char input = getchar();
        if (input == 'x') {
            return 1;  
        }
    }
    return 0;  
}

bool checkneonate(char* command)
{
    char* token = strtok(command," ");
    if(strcmp("neonate",token) == 0)
    {
        token = strtok(NULL," ");
        token = strtok(NULL," ");
        int time = atoi(token);
        struct termios old_termios;

    set_noncanonical_mode(&old_termios);

    while (1) {
        get_most_recent_process();  

        for (int i = 0; i < time; i++) {
            if (checkforx()) {

                restore_terminal_mode(&old_termios);
                return 0;
            }
            sleep(1);
        }
    }

    restore_terminal_mode(&old_termios);
        return true;
    }
    return false;
}