//standard libs
#define WIN32_LEAN_AND_MEAN
#include <stdio.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>

//custom libs
#include "utils/current_time.h"
#include "utils/config.h"
#include "utils/help_menu.h"
#include "listener/listener_main.h"
#include "agents/agent_main.h"
#include "payloads/payload_main.h"
#include "utils/logs_widget.h"

// global vars
char user_input_buffer[64];
char username[64];
char current_time[9];
char *terminal_path = "home";



// ascii banner
void ascii_banner() {
    printf("    _______  _______  _______  _        _______          \n");
    printf("   (  ____ \\(  ____ )(  ____ \\( (    /|/ ___   )|\\     /|\n");
    printf("   | (    \\/| (    )|| (    \\/|  \\  ( |\\/   )  |( \\   / )\n");
    printf("   | (__    | (____)|| (__    |   \\ | |    /   ) \\ (_) / \n");
    printf("   |  __)   |     __)|  __)   | (\\ \\) |   /   /   \\   /  \n");
    printf("   | (      | (\\ (   | (      | | \\   |  /   /     ) (   \n");
    printf("   | )      | ) \\ \\__| (____/\\| )  \\  | /   (_/\\   | |   \n");
    printf("   |/       |/   \\__/\\_______/|/    )_)(_______/   \\_/   \n");
    printf("                                                      \n");

    printf("[%s] [*] Frenzy [Version 1.0] made by gatekeeperr\n", current_time);
    printf("[%s] [!] Only Use at systems you have permission to test.\n", current_time);
    printf("[%s] [*] Type help for available commands.\n", current_time);
    log_this("Frenzy started");
}


// main
int cli_main(){
    srand((unsigned)time(NULL) ^ (unsigned)GetCurrentProcessId());
    

    // time
    get_current_time(current_time, sizeof(current_time));

    // start  banner
    ascii_banner();
    

    
    // load username ones, if no username exists create new one:
    if (load_username(username, sizeof username) == 0) {
        printf("Enter Username (only visible to you): ");

        if (fgets(username, sizeof username, stdin) == NULL) {
            printf("Username saved in AppData\\Roaming\\Frenzy\\config.txt");
            return 1;
        }
            

        username[strcspn(username, "\r\n")] = '\0';

        if (save_username(username) == 0) {
            printf("Username could not be saved\n");
        }
            
    }


    while(1) {
        printf("\n");
        printf("\n");
        printf("[%s] %s@frenzy: root\\%s> ", current_time, username, terminal_path);
        fgets(user_input_buffer, sizeof(user_input_buffer), stdin);
        user_input_buffer[strcspn(user_input_buffer, "\n")] = 0;
        printf("\n");

        if (strcmp(user_input_buffer, "startmenu") == 0) {
            printf("\033[2J\033[H");
            ascii_banner();
        }

        else if (strcmp(user_input_buffer, "home") == 0) {
            terminal_path = "home";
        }

        
        else if (strcmp(user_input_buffer, "help") == 0) {
            terminal_path = "home\\help";
            help_menu();
            terminal_path = "home";
        
        }

        else if (strcmp(user_input_buffer, "clear") == 0) {
            printf("\033[2J\033[H");
        }

        else if (strcmp(user_input_buffer, "listeners") == 0) {
            terminal_path = "listeners";
            listener_main();
            terminal_path = "home";
        }

        else if (strcmp(user_input_buffer, "agents") == 0) {
            terminal_path = "agents";
            agent_main();
            terminal_path = "home";
        }

        else if (strcmp(user_input_buffer, "payloads") == 0) {
            terminal_path = "payloads";
            payload_main();
            terminal_path = "home";
        }

        else if (strcmp(user_input_buffer, "logs") == 0) {
            _beginthreadex(NULL, 0, start_log_widget, NULL, 0, NULL);
        }

        else if (strcmp(user_input_buffer, "exit") == 0) {
            char yes_no_buffer[64];
            printf("[*] Do you really wanna exit? (y/n)\n");
            printf(">");
            fgets(yes_no_buffer, sizeof(yes_no_buffer), stdin);
            yes_no_buffer[strcspn(yes_no_buffer, "\n")] = '\0';
            if (strcmp(yes_no_buffer, "y") == 0 || strcmp(yes_no_buffer, "Y") == 0) {
                printf("[*] Exiting\n");
                exit(0);
            }
            else if (strcmp(yes_no_buffer, "n") == 0 || strcmp(yes_no_buffer, "N") == 0) {
                continue;
            }

            else {
                continue;
            }
        }

        else {
            printf("[-] Command not found\n");
            log_this("Command not found");
        }

        
        

    }
    return 0;
}