#include "../utils/crypto.h"
#include <stdio.h>
#include <winsock2.h>
#include <windows.h>
#include <bcrypt.h>
#include <string.h>
#include <stdlib.h>
#include "listener_tcp.h"
#include <process.h>
#include "../utils/generate_id.h"
#include "../utils/current_time.h"
#include "../payloads/payload_main.h"
#include "../utils/logs_widget.h"


char current_time[];
char key[16] = "SecretKey12345";

#define BUFFER_SIZE 1024
#define MAX_AGENTS 64

AgentContext* agents[MAX_AGENTS];
int agent_count = 0;


void encrypted_send(SOCKET sock, char* data, int data_len, char* key) {
    char iv[16];
    BCryptGenRandom(NULL, iv, 16, BCRYPT_USE_SYSTEM_PREFERRED_RNG);
    char encrypted[4096];
    int enc_len = sizeof(encrypted);
    aes_encrypt(data, data_len, key, iv, encrypted, &enc_len);
    int total = 16 + enc_len;
    send(sock, (char*)&total, 4, 0);
    send(sock, iv, 16, 0);
    send(sock, encrypted, enc_len, 0);
}

int encrypted_recv(SOCKET sock, char* out, int out_size, char* key) {
    int total;
    recv(sock, (char*)&total, 4, 0);
    char iv[16];
    recv(sock, iv, 16, 0);
    int enc_len = total - 16;
    char encrypted[4096];
    recv(sock, encrypted, enc_len, 0);
    int dec_len = out_size;
    aes_decrypt(encrypted, enc_len, key, iv, out, &dec_len);
    out[dec_len] = '\0';
    return dec_len;
}




static unsigned __stdcall beacon_handler(void* arg) {
    AgentContext* client = arg;
    

    while (1) {

        int total;
        recv(client->client_socket, (char*)&total, 4, 0);

        char iv[16];
        recv(client->client_socket, iv, 16, 0);

        char encrypted[4096];
        int enc_len = total - 16;
        int received = recv(client->client_socket, encrypted, enc_len, 0);
        if (received <= 0) break;

        char buf[4096];
        int dec_len = sizeof(buf);
        aes_decrypt(encrypted, enc_len, key, iv, buf, &dec_len);
        buf[dec_len] = '\0';

        if (strcmp(buf, "EXIT") == 0) {
            client->connected = 0;
            break;
        }
        if (strcmp(buf, "POLL") != 0) {
            printf("    \n%s\n", buf);
            {
                char log_buf[512];
                snprintf(log_buf, sizeof(log_buf), "[%s] %s", client->id, buf);
                log_this(log_buf);
            }
        }
        
        

        if (client->pending_task[0] != '\0') {
            encrypted_send(client->client_socket, client->pending_task, strlen(client->pending_task), key);
            client->pending_task[0] = '\0';
        }


        else {
            encrypted_send(client->client_socket, "NOP", 3, key);
        }
    }
    return 0;
}



static unsigned __stdcall accept_thread(void* arg)
{

    srand((unsigned)time(NULL) ^ (unsigned)GetCurrentProcessId());
    Listener* listener = arg;
    for (;;) {
        SOCKET client_socket = accept(listener->listen_socket, NULL, NULL);

        if (client_socket == INVALID_SOCKET) {
            break;
        }

        


        AgentContext* client = calloc(1, sizeof(*client));
        client->client_socket = client_socket;
        agents[agent_count] = client;
        struct sockaddr_in addr;
        int addr_len = sizeof(addr);
        getpeername(client_socket, (struct sockaddr*)&addr, &addr_len);

        client->port = ntohs(addr.sin_port); // port
        inet_ntop(AF_INET, &addr.sin_addr, client->ip, sizeof(client->ip)); // ip
        char id[7];
        get_current_time(current_time, 9);
        strncpy_s(client->connection_time, sizeof(client->connection_time), current_time, _TRUNCATE);
        generate_id(id);
        strncpy_s(client->id, sizeof(client->id), id, _TRUNCATE);
        agent_count++;
        
        printf("[+] New Connection '%s' from: %s:%d\n", client->id, client->ip, client->port);
        {
            char log_buf[128];
            snprintf(log_buf, sizeof(log_buf), "TCP Agent '%s' connected %s:%d", client->id, client->ip, client->port);
            log_this(log_buf);
        }
        client->connected = 1;

        _beginthreadex(NULL, 0, beacon_handler, client, 0, NULL);


    }
    return 0;
}



Listener* listener_start(char *name, unsigned short port, char *type) {
	WSADATA wsa;
	struct sockaddr_in address;


    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("WSAStartup failed");
        return NULL;
    }

    Listener* listener = calloc(1, sizeof(*listener));

    
    if (listener == NULL) {
        WSACleanup();
        return NULL;
    }
    strncpy_s(listener->name, sizeof(listener->name), name, _TRUNCATE);
    strncpy_s(listener->type, sizeof(listener->type), type, _TRUNCATE);
    listener->port = port;
    


	

	listener->listen_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (listener->listen_socket == INVALID_SOCKET) {
		printf("socket creation failed %lu", WSAGetLastError());
		WSACleanup();
        free(listener);
		return NULL;
	}

	memset(&address, 0, sizeof(address));
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = htonl(INADDR_ANY);
	address.sin_port = htons(port);

	if (bind(listener->listen_socket, (struct sockaddr*)&address, sizeof(address)) == SOCKET_ERROR) {
		printf("bind failed %lu", WSAGetLastError());
		closesocket(listener->listen_socket);
        free(listener);
		WSACleanup();
		return NULL;
	}

	if (listen(listener->listen_socket, SOMAXCONN) == SOCKET_ERROR) {
		printf("listen failed %lu", WSAGetLastError());
		closesocket(listener->listen_socket);
        free(listener);
		WSACleanup();
		return NULL;
	}


    uintptr_t thread_id = _beginthreadex(NULL, 0, accept_thread, listener, 0, NULL);

    if (thread_id == 0) {
        closesocket(listener->listen_socket);
        WSACleanup();
        free(listener);
        return NULL;
    }

    listener->thread = (HANDLE)thread_id;

    printf("[+] TCP listener '%s' runs on Port: %d\n", name, port);
    printf("[+] Listener status: active\n");
    {
        char log_buf[128];
        snprintf(log_buf, sizeof(log_buf), "TCP listener '%s' started on port %d", name, port);
        log_this(log_buf);
    }
    return listener;


}