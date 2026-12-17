#ifndef PAYLOAD_MAIN_H
#define PAYLOAD_MAIN_H

typedef struct {
    char name[64];
    char protocol[16];
    char arch[8];
    char os[64];
    char description[128];
    char filename[64];
} PayloadEntry;


void payload_main();

#endif
