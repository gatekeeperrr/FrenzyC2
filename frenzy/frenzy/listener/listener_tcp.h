#ifndef LISTENER_TCP_H
#define LISTENER_TCP_H

#include <winsock2.h>
#include <windows.h>


typedef enum {
    LISTENER_ACTIVE,
    LISTENER_STOPPED,
    LISTENER_ERROR,
    LISTENER_DELETED
} ListenerStatus;

typedef struct {
    char name[64];
    unsigned short port;
    char type[64];
    SOCKET listen_socket;
    HANDLE thread;
    volatile LONG status;
} Listener;

typedef struct {
    SOCKET client_socket; // wo die einzelne verbindung gespeichert ist
    char ip[46];
    unsigned short port;
    char hostname[64];
    char os[64];
    char id[64];
    char pending_task[256];
    int connected;
    char connection_time[256];
} AgentContext;

extern AgentContext* agents[];
extern int agent_count;



Listener* listener_start(char* name, unsigned short port, char* type);


#endif