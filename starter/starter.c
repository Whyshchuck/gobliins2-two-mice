/* Starts Gobliins 2 for two players at one computer: two mice, a goblin
 * each (see scummvm/engines/gob/twomice.h). */
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <wchar.h>
#include <stdio.h>
#include <string.h>

/* As it is given out: the game goes into the folder "game" next to the
 * program. (LOCAL and POLISH are the author's own installations: the game as
 * it is, and a Polish translation of it.) */
#if defined(POLISH)
#define GAME L"..\\Gobliins2-spolszczenie\\proba"
#define SAVES L"zapisy-pl"
#elif defined(LOCAL)
#define GAME L"..\\goblins2"
#define SAVES L"zapisy"
#else
#define GAME L"game"
#define SAVES L"saves"
#endif
#define GAME_FILE L"game-path.txt"
#define TITLE L"Gobliins 2 \x2014 two players"

static wchar_t dir[MAX_PATH];

static int exists(const wchar_t *path) {
	return GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES;
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE prev, LPWSTR args, int show) {
	wchar_t exe[MAX_PATH], game[MAX_PATH], path[MAX_PATH], cmd[4096];
	const wchar_t *title = TITLE;
	STARTUPINFOW si;
	PROCESS_INFORMATION pi;
	FILE *f;

	GetModuleFileNameW(NULL, dir, MAX_PATH);
	*(wcsrchr(dir, L'\\') + 1) = 0;
	swprintf(exe, MAX_PATH, L"%lsprogram\\scummvm.exe", dir);

	/* The game: in our folder, unless game-path.txt says otherwise. */
	swprintf(game, MAX_PATH, L"%ls" GAME, dir);
	swprintf(path, MAX_PATH, L"%ls" GAME_FILE, dir);
	f = _wfopen(path, L"rt, ccs=UTF-8");
	if (f) {
		if (fgetws(path, MAX_PATH, f)) {
			path[wcscspn(path, L"\r\n")] = 0;
			if (path[0])
				wcscpy(game, path);
		}
		fclose(f);
	}
	GetFullPathNameW(game, MAX_PATH, path, NULL);
	wcscpy(game, path);

	swprintf(path, MAX_PATH, L"%ls\\INTRO.STK", game);
	if (!exists(path)) {
		/* (Somebody copied the game's whole folder into ours.) */
		WIN32_FIND_DATAW fd;
		HANDLE h;
		swprintf(path, MAX_PATH, L"%ls\\*", game);
		h = FindFirstFileW(path, &fd);
		if (h != INVALID_HANDLE_VALUE) {
			do {
				if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && fd.cFileName[0] != L'.') {
					swprintf(path, MAX_PATH, L"%ls\\%ls\\INTRO.STK", game, fd.cFileName);
					if (exists(path)) {
						swprintf(path, MAX_PATH, L"%ls\\%ls", game, fd.cFileName);
						wcscpy(game, path);
						break;
					}
				}
			} while (FindNextFileW(h, &fd));
			FindClose(h);
		}
		swprintf(path, MAX_PATH, L"%ls\\INTRO.STK", game);
	}
	if (!exists(exe) || !exists(path)) {
		wchar_t msg[1024];
		swprintf(msg, 1024, exists(exe) ? L"Gobliins 2 was not found in\n%ls\n\nCopy your own copy of the game there (INTRO.STK and the files that came with it) and start again.\n\nIf you would rather leave the game where it is, put the path to it into " GAME_FILE L"." : L"The program is missing:\n%ls", exists(exe) ? game : exe);
		MessageBoxW(NULL, msg, title, MB_ICONWARNING);
		return 1;
	}

	swprintf(path, MAX_PATH, L"%ls" SAVES, dir);
	CreateDirectoryW(path, NULL);
	SetEnvironmentVariableW(L"SCUMMVM_TWO_MICE", L"1");
#if defined(LOCAL) || defined(POLISH)
	/* (For looking around: ] and [ go to the next and the previous level.) */
	SetEnvironmentVariableW(L"SCUMMVM_TWO_MICE_JUMP", L"1");
#endif
	swprintf(cmd, 4096, L"\"%ls\" -c \"%ls" SAVES L"\\scummvm.ini\" --savepath=\"%ls" SAVES L"\" -l \"%ls" SAVES L"\\scummvm.log\" -d0 --no-fullscreen --aspect-ratio -p \"%ls\" --auto-detect",
		exe, dir, dir, dir, game);
	memset(&si, 0, sizeof(si));
	si.cb = sizeof(si);
	if (!CreateProcessW(exe, cmd, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, dir, &si, &pi)) {
		MessageBoxW(NULL, L"The game could not be started.", title, MB_ICONWARNING);
		return 1;
	}
	CloseHandle(pi.hThread);
	CloseHandle(pi.hProcess);
	return 0;
}
