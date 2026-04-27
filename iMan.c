#include "iMan.h"


void fetch_man_page(const char* command) {
    int sockfd;
    struct sockaddr_in server_addr;
    struct hostent *server;
    char request[BUFFER_SIZE];
    char buffer[BUFFER_SIZE];

    const char *hostname = "man.he.net";
    char path[PATH_SIZE];

    snprintf(path, sizeof(path), "/?topic=%s&section=all", command);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server = gethostbyname(hostname);
    if (server == NULL) {
        fprintf(stderr, "Error: No such host found\n");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    memcpy(&server_addr.sin_addr.s_addr, server->h_addr, server->h_length);

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    snprintf(request, sizeof(request),
             "GET %s HTTP/1.1\r\n"
             "Host: %s\r\n"
             "Connection: close\r\n\r\n", path, hostname);

    if (send(sockfd, request, strlen(request), 0) < 0) {
        perror("Send failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    int bytes_received;
    while ((bytes_received = recv(sockfd, buffer, BUFFER_SIZE - 1, 0)) > 0) {
        buffer[bytes_received] = '\0';  
        int line = 0;
        int flag = 0;
        for(int i=0; i<bytes_received+1; i++)
        {
            if(line < 6)
            {
                if(buffer[i] == '\n')
                {
                    line++;
                }
            }
            else
            {
                if(buffer[i] == '<')
                {
                    flag = 1;
                }
                else if (buffer[i] == '>')
                {
                    flag = 0;
                }
                else
                {
                    if(flag == 0)
                    printf("%c", buffer[i]);
                }
            }
        }
    }

    if (bytes_received < 0) {
        perror("Receiving failed");
    }

    close(sockfd);
}


bool checkiMAn(char* command)
{
    char* token = strtok(command," ");
    if(strcmp("iMan",token) == 0)
    {
        token = strtok(NULL," ");
        fetch_man_page(token);
        return true;
    }
    return false;
}

