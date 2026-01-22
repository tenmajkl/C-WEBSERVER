#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <stdlib.h>

#define PORT 8000

char* http_magic(char* buffer, int* response_len)
{
    #define RESPONSE_MAX 128000
    char* response = malloc(RESPONSE_MAX * sizeof(char));
    if (response == NULL) {
        return NULL;
    }
    char file[64];

    if (sscanf(buffer, "GET %63[^ ]", file) == 1) {
        if (strcmp(file, "/") == 0) {
            strcpy(file, "/index.html");
        }
        char* actual_f = file + 1;
        FILE* f = fopen(actual_f, "r");
        if (f == NULL) {
            strcpy(response, "HTTP/1.1 404 Not found\r\nContent-Type: text/html\r\n\r\nNenalezen bro\r\n");

            *response_len = strlen(response);

            return response;
        }

        // SHOUTOUT POINTER ARITHMETIC
        strcpy(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n");
        int res_lengt = strlen(response);
        char* content = response + res_lengt;
        fread(content, 1, RESPONSE_MAX - res_lengt, f);

        fclose(f);
    } else {
        strcpy(response, "HTTP/1.1 400 Bad request\r\nContent-Type: text/html\r\n\r\nspatny request vro\r\n");
    }


    *response_len = strlen(response);

    return response;
}

int main(void)
{
    int server;
    int opt = 1;
    if ((server = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        puts("cooked");
        return 1;
    }

    if (setsockopt(server, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        puts("cooked");
        return 1;
    }

    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server, (struct sockaddr*)&address, sizeof(address)) < 0) {
        shutdown(server, 1);
        puts("cooked");
        return 1;
    }

    if (listen(server, 1) < 0) {
        shutdown(server, 1);
        puts("cooked");
        return 1;
    }

    char request[16000];

    while ("GLAZMO HOLDS THE POWER") {
        struct sockaddr_in cli;
        socklen_t len = sizeof(cli);
        int client = accept(server, (struct sockaddr*)&cli, &len);
        if (client < 0) {
            puts("cooked");
            continue;
        }

        int res_len;
        if (recv(client, request, 16000-1, 0) < 0) {
            puts("cooked");
            return 1;
        }
        char* response = http_magic(request, &res_len);

        if (response == NULL) {
            puts("cooked");
            continue;
        }

        send(client, response, res_len, 0);

        free(response);

        shutdown(client, 1);
    }
}
