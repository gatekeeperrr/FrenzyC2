#include <stdio.h>
#include "agent_help_menu.h"

void agent_help_menu() {
    printf("\033[34m[*] Available Commands:\033[0m\n\n");
    printf("Command              Description                Arguments             \n");
    printf("---------           -------------              ------------           \n");
    printf("help                 show help                      -                 \n");
    printf("agentlogs            show 'active agents' widget    -                 \n");
    printf("home                 comeback home                  -                 \n");
    printf("list                 list all agents                -                 \n");
    printf("arename              rename agent              <agent_id> <new_name>  \n");
    printf("interact             interact with agent       <agent_id>             \n");
}