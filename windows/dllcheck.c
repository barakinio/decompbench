/* Harness-only object, linked into example.exe and minigzip.exe (never into zlib).
 *
 * Before main() runs, it appends the full path of the zlib1.dll this process actually
 * loaded to the file named by DECOMPBENCH_DLL_REPORT (one UTF-8 line per process). The
 * test runner checks that path after every run, so a test can never pass against some
 * other zlib1.dll found on PATH. The Linux pilot silently tested the system zlib until it
 * gained the equivalent check.
 */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

static void __cdecl decompbench_dllcheck(void)
{
    const char *report = getenv("DECOMPBENCH_DLL_REPORT");
    wchar_t wpath[MAX_PATH * 4];
    char path[MAX_PATH * 12];
    HMODULE h;
    FILE *f;

    if (report == NULL || report[0] == '\0')
        return;
    h = GetModuleHandleW(L"zlib1.dll");
    if (h == NULL || GetModuleFileNameW(h, wpath, MAX_PATH * 4) == 0)
        lstrcpyW(wpath, L"<zlib1.dll not loaded>");
    if (WideCharToMultiByte(CP_UTF8, 0, wpath, -1, path, sizeof path, NULL, NULL) == 0)
        lstrcpyA(path, "<path conversion failed>");
    f = fopen(report, "a");
    if (f != NULL) {
        fprintf(f, "%s\n", path);
        fclose(f);
    }
}

/* Runs during C runtime start-up, after the loader has resolved zlib1.dll. */
#pragma section(".CRT$XCU", read)
__declspec(allocate(".CRT$XCU")) void (__cdecl *decompbench_dllcheck_init)(void) =
    decompbench_dllcheck;
