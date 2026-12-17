#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "listener_main.h"
#include "listener_tcp.h"
#include "../utils/current_time.h"
#include "listener_help_menu.h"
#include "listener_http.h"
#include "../utils/logs_widget.h"

int listener_count = 0;
Listener* listeners[16];



void listener_main() {

	extern char username[];
	extern char current_time[];
	char user_input_listener[64];
	const char* status_names[] = { "active", "stopped", "error" };
	char *commands;
	unsigned short port;
	
	

	while (1) {
		get_current_time(current_time, 9);
		printf("\n");
		printf("[%s] %s@frenzy: root\\listeners>", current_time,username);
		fgets(user_input_listener, sizeof(user_input_listener), stdin);
		printf("\n");
		user_input_listener[strcspn(user_input_listener, "\n")] = 0;

		char* context = NULL;

		commands = strtok_s(user_input_listener, " ", &context);
		if (commands == NULL) continue;

		if (strcmp(commands, "lnew") == 0) {
			char* name = strtok_s(NULL, " ", &context);
			char* port_string = strtok_s(NULL, " ", &context);
			char* listener_type = strtok_s(NULL, " ", &context);
			if (name != NULL && port_string != NULL && listener_type != NULL) {
				port = atoi(port_string);
				if (strcmp(listener_type, "tcp") == 0) {
					listeners[listener_count] = listener_start(name, port, "tcp");
					listener_count++;
				}

				else if (strcmp(listener_type, "http") == 0) {
					listeners[listener_count] = listener_start_http(name, port, "http");
					listener_count++;
				}

				else {
					printf("[-] no listener type like this\n");
				log_this("Invalid listener type");
				}
				
				
			}
			else {
				printf("[-] Usage: lnew <name> <port> <type>\n");
			}
		}

		else if (strcmp(commands, "list") == 0) {
			printf("\033[34m[*] Listing all listeners:\033[0m\n\n");
			printf("  %-16s %-10s %-10s %s\n", "Name", "Port", "Status", "Type");
			printf("  %-15s %-10s %-10s %s\n", "------", "------", "--------", "-----");
			for (int i = 0; i < listener_count; i++) {
				printf("  %-16s %-10d %-10s %s\n", listeners[i]->name, listeners[i]->port, status_names[listeners[i]->status], listeners[i]->type);
			}
		}

		else if (strcmp(commands, "lrename") == 0) {
			char* old_name = strtok_s(NULL, " ", &context);
			char* new_name = strtok_s(NULL, " ", &context);
			if (old_name == NULL || new_name == NULL) {
				printf("[*] Usage: lrename <old name> <new name>");
				continue;
			}
			int found = 0;
			for (int i = 0; i < listener_count; i++) {
				if (strcmp(listeners[i]->name, old_name) == 0) {
					strncpy_s(listeners[i]->name, sizeof(agents[i]->id), new_name, _TRUNCATE);
					printf("[+] Listener renamed to %s\n", new_name);
					log_this("Listener renamed");
					found = 1;
					break;
				}
			}
			if (found < 1) {
				printf("[-] Listener does not exist or wrong usage!\n");
			}
		}

		else if (strcmp(commands, "lremove") == 0) {
			char *name = strtok_s(NULL, " ", &context);
			if (name != NULL) {
				remove_listener(name);
			}
			else {
				printf("[-] Usage: lremove <name>\n");
			}
		}


		else if (strcmp(commands, "home") == 0) {
			break;
		}

		else if (strcmp(commands, "help") == 0) {

			listener_help_menu();
		}

		else if (strcmp(commands, "clear") == 0) {

			printf("\033[2J\033[H");
		}

		
		else {
			printf("[*] Command not found\n");
		}
	}
	



}