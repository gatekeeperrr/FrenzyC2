#include <stdio.h>
#include "../listener/listener_tcp.h"
#include "../utils/logs_widget.h"



void agent_interact(char *id) {
	for (int i = 0; i < agent_count; i++) {
		if (strcmp(agents[i]->id, id) == 0) {

			while (1) {
				
				if (agents[i]->connected == 0) {
					printf("\n[*] Agent disconneted\n");
					log_this("Agent disconnected");
					break;
				}
				char buf[256];
				printf("agent@%s::>", id);
				
				fgets(buf, sizeof(buf), stdin);
				buf[strcspn(buf, "\n")] = 0;
				if (strcmp(buf, "back") == 0) break;
				{
					char log_buf[512];
					snprintf(log_buf, sizeof(log_buf), "[%s] > %s", id, buf);
					log_this(log_buf);
				}
				strncpy_s(agents[i]->pending_task, sizeof(agents[i]->pending_task), buf, _TRUNCATE);
			}
			return;
		}
	}
	printf("[-] No agent with this id\n");
	log_this("Agent ID not found");

}