#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/current_time.h"
#include "../listener/listener_tcp.h"
#include "payload_help_menu.h"
#include "payload_main.h"

void payload_main() {
	extern char username[];
	extern char current_time[];
	char user_input_payload[64];
	char* cmd;


	while (1) {
		get_current_time(current_time, 9);
		printf("\n");
		printf("[%s] %s@frenzy: root\\payloads>", current_time, username);
		fgets(user_input_payload, sizeof(user_input_payload), stdin);
		printf("\n");
		user_input_payload[strcspn(user_input_payload, "\n")] = 0;

		char* context = NULL;

		cmd = strtok_s(user_input_payload, " ", &context);
		if (cmd == NULL) continue;

		if (strcmp(cmd, "help") == 0) {
			payload_help_menu();
		}

		else if (strcmp(cmd, "home") == 0) {
			break;
		}

		else if (strcmp(cmd, "list") == 0) {

			char buffer[1024];
			FILE* fp = fopen("payloads\\payloads.idx", "r");
			if (fp == NULL) {
				printf("[-] Error can not open the file payloads.idx");
				return;
			}
			printf("\033[34m[*] Listing all payloads:\033[0m\n\n");
			printf("  %-15s %-10s %-6s %-8s %s\n", "Name", "OS", "Arch", "Type", "Description");
			printf("  %-15s %-10s %-6s %-8s %s\n", "-------", "------", "----", "-----", "----------");
			while (fgets(buffer, sizeof(buffer), fp) != 0) {
				buffer[strcspn(buffer, "\r\n")] = '\0';
				char* ctx = NULL;
				char* name = strtok_s(buffer, "|", &ctx);
				char* arch = strtok_s(NULL, "|", &ctx);
				char* os = strtok_s(NULL, "|", &ctx);
				char* type = strtok_s(NULL, "|", &ctx);
				char* desc = strtok_s(NULL, "|", &ctx);

				if (name && os && arch && type) {
					printf("  %-14s %-10s %-6s %-8s %s\n", name, os, arch, type, desc);
				}
					
			}
			fclose(fp);
		}

		else if (strcmp(user_input_payload, "info") == 0) {
			char buffer[1024];
			char* name = strtok_s(NULL, " ", &context);
			if (name == NULL) continue;
			char filename[128];
			snprintf(filename, sizeof(filename), "%s.txt", name);
			FILE* fp = fopen(filename, "r");
			if (fp == NULL) {
				printf("[-] Error can not open the file %s\n", filename);
				continue;
			}
			while (fgets(buffer, sizeof(buffer), fp) != NULL){
				printf("%s", buffer);
				
			}
			printf("\n");
			fclose(fp);
			
		}

		else if (strcmp(cmd, "clear") == 0) {
			printf("\033[2J\033[H");
		}

		else {
			printf("[*] Command not found\n");
		}
	}

}