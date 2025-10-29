CC = gcc
CFLAGS = -Wall
LIBS = -lws2_32

SERVER = servidor.exe
CLIENT = cliente.exe

all: $(SERVER) $(CLIENT)

$(SERVER): servidor.c
	$(CC) servidor.c -o $(SERVER) $(CFLAGS) $(LIBS)

$(CLIENT): cliente.c
	$(CC) cliente.c -o $(CLIENT) $(CFLAGS) $(LIBS)


clean:
	del $(SERVER) $(CLIENT)
