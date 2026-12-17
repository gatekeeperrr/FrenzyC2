#ifndef LOGS_WIDGET_H
#define LOGS_WIDGET_H

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

unsigned __stdcall start_log_widget(void* arg);
void log_this(char* msg);

#endif
