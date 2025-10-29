/*
  Cliente HTTP
  Aluno: Rafael Vitor Teixeira Rezende Dutra
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <windows.h>

#define BUFFER_SIZE 4096

typedef struct
{
    char host[256];
    int port;
    char path[1024];
} URLInfo;

int analisar_url(const char *url, URLInfo *info)
{
    if (strncmp(url, "http://", 7) != 0)
        return -1;

    const char *host_start = url + 7;
    const char *path_start = strchr(host_start, '/');
    if (!path_start)
        path_start = url + strlen(url);

    char hostport[256];
    strncpy(hostport, host_start, path_start - host_start);
    hostport[path_start - host_start] = '\0';

    char *port_ptr = strchr(hostport, ':');
    if (port_ptr)
    {
        *port_ptr = '\0';
        info->port = atoi(port_ptr + 1);
    }
    else
    {
        info->port = 80;
    }

    strcpy(info->host, hostport);
    strcpy(info->path, (*path_start) ? path_start : "/");
    return 0;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Uso: %s http://host[:porta]/caminho\n", argv[0]);
        return 1;
    }

    URLInfo url;
    if (analisar_url(argv[1], &url) != 0)
    {
        printf("URL inválida.\n");
        return 1;
    }

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    struct hostent *he = gethostbyname(url.host);
    if (!he)
    {
        printf("Erro ao resolver host %s\n", url.host);
        return 1;
    }

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(url.port);
    server.sin_addr = *((struct in_addr *)he->h_addr);
    memset(&(server.sin_zero), 0, 8);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0)
    {
        printf("Erro ao conectar ao host %s:%d\n", url.host, url.port);
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    char request[2048];
    sprintf(request, "GET %s HTTP/1.0\r\nHost: %s\r\n\r\n", url.path, url.host);
    send(sock, request, strlen(request), 0);

    char buffer[BUFFER_SIZE];
    int received;
    FILE *fp = NULL;
    char filename[512];

    int is_list = (url.path[strlen(url.path) - 1] == '/');

    received = recv(sock, buffer, BUFFER_SIZE, 0);
    if (received <= 0)
    {
        printf("Erro: Nenhuma resposta do servidor.\n");
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    buffer[received] = '\0';
    char *body = strstr(buffer, "\r\n\r\n");
    if (!body)
    {
        printf("Resposta invalida do servidor.\n");
        closesocket(sock);
        WSACleanup();
        return 1;
    }
    body += 4;

    if (strncmp(buffer, "HTTP/", 5) == 0)
    {
        int code;
        if (sscanf(buffer, "HTTP/%*s %d", &code) == 1)
        {
            if (code != 200)
            {
                printf("Erro: Servidor retornou HTTP %d\n", code);
                closesocket(sock);
                WSACleanup();
                return 1;
            }
        }
    }

    CreateDirectory("downloads", NULL);

    if (!is_list)
    {
        char *p = strrchr(url.path, '/');
        if (p && *(p + 1))
            sprintf(filename, "downloads\\%s", p + 1);
        else
            sprintf(filename, "downloads\\downloaded_file");

        fp = fopen(filename, "wb");
        if (!fp)
        {
            printf("Erro ao criar arquivo %s\n", filename);
            closesocket(sock);
            WSACleanup();
            return 1;
        }
        printf("Baixando arquivo: %s\n", filename);
        fwrite(body, 1, received - (body - buffer), fp);
    }
    else
    {
        fwrite(body, 1, received - (body - buffer), stdout);
    }

    while ((received = recv(sock, buffer, BUFFER_SIZE, 0)) > 0)
    {
        if (!is_list)
            fwrite(buffer, 1, received, fp);
        else
            fwrite(buffer, 1, received, stdout);
    }

    if (fp)
        fclose(fp);
    closesocket(sock);
    WSACleanup();
    return 0;
}
