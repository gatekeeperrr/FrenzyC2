#include <stdio.h>
#include "listener_tcp.h"
#include "listener_main.h"

void remove_listener(const char* name) {

	for (int i = 0; i < listener_count; i++) {
		if (strcmp(listeners[i]->name, name) == 0) {
			closesocket(listeners[i]->listen_socket);

			for (int j = i; j < listener_count - 1; j++) {
				listeners[j] = listeners[j + 1];
			}
			listener_count--;

			printf("[+] Listener %s removed successfully.\n", name);
			return;
		}
		else if (i == listener_count - 1) {
			printf("[-] Listener %s not found.\n", name);
		}
	}

}