#include <stdio.h>
#include <windows.h>
#include <stdlib.h>




void generate_id(char* final_id) {

	const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	const size_t charset_length = strlen(charset);
	for (int i = 0; i < 6; i++) {
		final_id[i] = charset[rand() % charset_length];
		
	}
	final_id[7] = '\0';

}