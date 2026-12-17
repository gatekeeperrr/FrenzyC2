#include <stdio.h>
#include "help_menu.h"

void help_menu() {
    printf("\033[34m[*] Config file location:\033[0m C:\\Users\\Name\\AppData\\Roaming\\Frenzy\\config.txt \n");
    printf("\033[34m[*] Available Commands:\033[0m\n\n");
    printf("Command              Description                Arguments  \n");
    printf("---------           -------------              ------------\n");
    printf("help                 show help                      -      \n");
    printf("logs                 show log widget               -      \n");
    printf("startmenu            show ascii banner              -      \n");
    printf("home                 comeback home                  -      \n");
    printf("listeners            manage listeners               -      \n");
    printf("agents               manage agents                  -      \n");
    printf("payloads             info about payloads            -      \n");
    printf("exit                 exit                           -      \n");

}