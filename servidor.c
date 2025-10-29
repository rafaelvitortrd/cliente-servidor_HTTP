/*
  Servidor HTTP
  Aluno: Rafael Vitor Teixeira Rezende Dutra
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <windows.h>
#include <dirent.h>

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080
#define BUFFER_SIZE 4096

void send_404(SOCKET client)
{
  const char *msg = "HTTP/1.0 404 Not Found\r\nContent-Type: text/plain\r\n\r\nArquivo não encontrado";
  send(client, msg, strlen(msg), 0);
}

void send_file(SOCKET client, const char *filepath)
{
  FILE *fp = fopen(filepath, "rb");
  if (!fp)
  {
    send_404(client);
    return;
  }

  char header[512];
  sprintf(header, "HTTP/1.0 200 OK\r\nContent-Type: application/octet-stream\r\n\r\n");
  send(client, header, strlen(header), 0);

  char buffer[BUFFER_SIZE];
  size_t n;
  while ((n = fread(buffer, 1, BUFFER_SIZE, fp)) > 0)
  {
    send(client, buffer, n, 0);
  }
  fclose(fp);
}

void send_directory_listing(SOCKET client, const char *dirpath)
{
  char header[512];
  sprintf(header, "HTTP/1.0 200 OK\r\nContent-Type: text/html\r\n\r\n");
  send(client, header, strlen(header), 0);

  char html[BUFFER_SIZE];
  sprintf(html, "<html><head><title>%s</title></head><body><h1>%s</h1><ul>", dirpath, dirpath);
  send(client, html, strlen(html), 0);

  WIN32_FIND_DATA ffd;
  char search_path[MAX_PATH];
  sprintf(search_path, "%s\\*", dirpath);

  HANDLE hFind = FindFirstFile(search_path, &ffd);
  if (hFind != INVALID_HANDLE_VALUE)
  {
    do
    {
      if (strcmp(ffd.cFileName, ".") != 0 && strcmp(ffd.cFileName, "..") != 0)
      {
        sprintf(html, "<li><a href=\"%s\">%s</a></li>", ffd.cFileName, ffd.cFileName);
        send(client, html, strlen(html), 0);
      }
    } while (FindNextFile(hFind, &ffd) != 0);
    FindClose(hFind);
  }

  const char *footer = "</ul></body></html>";
  send(client, footer, strlen(footer), 0);
}

int main(int argc, char *argv[])
{
  if (argc != 2)
  {
    printf("Uso: %s <diretorio>\n", argv[0]);
    return 1;
  }

  const char *base_dir = argv[1];
  WSADATA wsa;
  WSAStartup(MAKEWORD(2, 2), &wsa);

  SOCKET server = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;
  memset(&(server_addr.sin_zero), 0, 8);

  bind(server, (struct sockaddr *)&server_addr, sizeof(server_addr));
  listen(server, 5);

  printf("Servidor iniciado na porta %d, servindo '%s'\n", PORT, base_dir);

  while (1)
  {
    struct sockaddr_in client_addr;
    int sin_size = sizeof(client_addr);
    SOCKET client = accept(server, (struct sockaddr *)&client_addr, &sin_size);
    if (client == INVALID_SOCKET)
      continue;

    char buffer[BUFFER_SIZE];
    int received = recv(client, buffer, BUFFER_SIZE - 1, 0);
    if (received <= 0)
    {
      closesocket(client);
      continue;
    }
    buffer[received] = '\0';

    char method[16], path[1024];
    sscanf(buffer, "%s %s", method, path);

    char full_path[MAX_PATH];
    sprintf(full_path, "%s%s", base_dir, path);

    DWORD attrs = GetFileAttributes(full_path);
    if (attrs != INVALID_FILE_ATTRIBUTES && !(attrs & FILE_ATTRIBUTE_DIRECTORY))
    {
      send_file(client, full_path);
    }
    else if (attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY))
    {
      char index_path[MAX_PATH];
      sprintf(index_path, "%s\\index.html", full_path);
      DWORD index_attrs = GetFileAttributes(index_path);
      if (index_attrs != INVALID_FILE_ATTRIBUTES)
      {
        send_file(client, index_path);
      }
      else
      {
        send_directory_listing(client, full_path);
      }
    }
    else
    {
      send_404(client);
    }

    closesocket(client);
  }

  closesocket(server);
  WSACleanup();
  return 0;
}
