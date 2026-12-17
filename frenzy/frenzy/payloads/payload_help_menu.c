#include <stdio.h>
#include "payload_help_menu.h"

void payload_help_menu() {
    printf("\033[34m[*] Payloads will be generated under: ..\\payloads\\ \n");
    printf("\033[34m[*] Available Commands:\033[0m\n\n");
    printf("Command              Description                     Arguments             \n");
    printf("---------           -------------                   ------------           \n");
    printf("help                 show help                           -                 \n");
    printf("home                 comeback home                       -                 \n");
    printf("list                 list all payloads                   -                 \n");
    printf("info                 info about specific payload       <name>              \n");
    printf("generate             generate payload           <name> <arch> <protocol> \n");
    
}