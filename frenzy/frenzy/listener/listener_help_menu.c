#include <stdio.h>
#include "listener_help_menu.h"

void listener_help_menu() {
    printf("\033[34m[*] Available Commands:\033[0m\n\n");
    printf("Command              Description                Arguments         \n");
    printf("---------           -------------              ------------       \n");
    printf("help                 show help                      -             \n");
    printf("home                 comeback home                  -             \n");
    printf("list                 list all listeners             -             \n");
    printf("lnew                 new listener            <name> <port> <type> \n");
    printf("lremove              remove listener         <name>               \n");
    printf("lrename              rename listener         <name> <new_name>    \n");

}