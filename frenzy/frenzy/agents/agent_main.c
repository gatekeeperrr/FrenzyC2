#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "../utils/current_time.h"
#include "agent_help_menu.h"
#include "agent_interact.h"
#include "../listener/listener_tcp.h"
#include "../utils/agents_widget.h"
#include "../utils/logs_widget.h"


AgentContext* agents[16];
int agent_count;

void agent_main() {

	extern char username[];
	extern char current_time[];
	char user_input_agent[64];
	char* cmd;


	while (1) {
		get_current_time(current_time, 9);
		printf("\n");
		printf("[%s] %s@frenzy: root\\agents>", current_time, username);
		fgets(user_input_agent, sizeof(user_input_agent), stdin);
		printf("\n");
		user_input_agent[strcspn(user_input_agent, "\n")] = 0;

		char* context = NULL;

		cmd = strtok_s(user_input_agent, " ", &context);
		if (cmd == NULL) continue;

		if (strcmp(cmd, "help") == 0) {
			agent_help_menu();
		}

		else if (strcmp(cmd, "interact") == 0) {
			char* agent_id = strtok_s(NULL, " ", &context);
			if (agent_id != NULL) {
				agent_interact(agent_id);
			}
			else {
				printf("[-] Usage: interact <id>\n");
			}

		}

		else if (strcmp(cmd, "arename") == 0) {
			char *old_name = strtok_s(NULL, " ", &context);
			char *new_name = strtok_s(NULL, " ", &context);
			if (old_name == NULL || new_name == NULL) {
				printf("[*] Usage: arename <old name> <new name>");
				continue;
			}
			int found = 0;
			for (int i = 0; i < agent_count; i++) {
				if (strcmp(agents[i]->id, old_name) == 0) {
					strncpy_s(agents[i]->id, sizeof(agents[i]->id), new_name, _TRUNCATE);
					printf("[+] Agent renamed to %s\n", new_name);
					log_this("Agent renamed");
					found = 1;
					break;
				}
			}
			if (found < 1) {
				printf("[-] agent does not exist or wrong usage!\n");
			log_this("Agent not found");
			} 
		}
		

		else if (strcmp(cmd, "list") == 0) {
			printf("\033[34m[*] Listing all agents:\033[0m\n\n");
			printf("  %-16s %-12s %-10s %s\n", "ID", "IP", "PORT", "TIME");
			printf("  %-15s %-12s %-10s %s\n", "------", "---------", "------", "--------");
			for (int i = 0; i < agent_count; i++) {
				printf("  %-15s %-12s %-10d %-10s\n", agents[i]->id, agents[i]->ip, agents[i]->port, agents[i]->connection_time);
			}

		}

		else if (strcmp(cmd, "clear") == 0) {
			printf("\033[2J\033[H");
		}
		
		

		else if (strcmp(cmd, "home") == 0) {
			break;

		}

		else if (strcmp(cmd, "agentlogs") == 0) {
			_beginthreadex(NULL, 0, start_agent_widget, NULL, 0, NULL);
		}

		

		else {
			printf("[*] Command not found\n");
		}
	}
	
}