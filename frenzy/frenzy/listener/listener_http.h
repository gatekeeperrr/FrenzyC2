#ifndef LISTENER_HTTP_H
#define LISTENER_HTTP_H

#include "listener_tcp.h"
#include <winsock2.h>
#include <windows.h>


Listener* listener_start_http(char* name, unsigned short port, char* type);

#endif 