#include <stdio.h>
#include <windows.h>
#include "current_time.h"

void get_current_time(char* time, size_t size) {
	SYSTEMTIME st;
	GetLocalTime(&st);

    snprintf(time, size, "%02d:%02d:%02d",
        st.wHour,
        st.wMinute,
        st.wSecond);
}

