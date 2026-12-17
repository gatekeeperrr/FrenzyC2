#include <stdio.h>
#include <windows.h>
#include <ShlObj.h>
#include "config.h"

static int get_config_path(wchar_t path[MAX_PATH]) {

	// search AppData path
	PWSTR app_data = NULL;
	wchar_t folder[MAX_PATH];

	HRESULT result = SHGetKnownFolderPath(&FOLDERID_RoamingAppData, KF_FLAG_CREATE, NULL, &app_data);

	if (result != S_OK) {
		return 0;
	}


	// Number of characters
	int length = swprintf(folder, MAX_PATH, L"%ls\\Frenzy", app_data);
	CoTaskMemFree(app_data);

	if (length == -1) {
		return 0;
	}

	if (CreateDirectoryW(folder, NULL) == 0 && GetLastError() != ERROR_ALREADY_EXISTS) {
		return 0;
	}

	length = swprintf_s(path, MAX_PATH, L"%ls\\config.txt", folder);

	if (length == -1) {
		return 0;
	}

	return 1;
}

int load_username(char* buffer, size_t size) {

	wchar_t path[MAX_PATH];
	FILE* file = NULL;

	if (get_config_path(path) == 0) {
		return 0;
	}
		
	// file open read
	if (_wfopen_s(&file, path, L"r") != 0) {
		return 0;
	}
		

	if (file == NULL) {
		return 0;
	}
		
	// reads name from buffer
	int loaded = fgets(buffer, (int)size, file) != NULL;
	fclose(file);

	if (loaded == 0) {
		return 0;
	}
		

	buffer[strcspn(buffer, "\r\n")] = '\0';

	if (buffer[0] == '\0') {
		return 0;
	}
		
	// if all checks are correct, 1 = success
	return 1;
}

int save_username(const char* username) {

	wchar_t path[MAX_PATH];
	FILE* file = NULL;

	if (get_config_path(path) == 0)
		return 0;

	if (_wfopen_s(&file, path, L"w") != 0)
		return 0;

	if (file == NULL)
		return 0;

	int saved = fprintf(file, "%s\n", username) >= 0;
	fclose(file);

	if (saved == 0)
		return 0;

	return 1;
}