/*
 * NoSleep - keep a Windows laptop awake.
 *
 * Runs in a console window and asks Windows (via SetThreadExecutionState)
 * to keep the display on and/or the system awake for as long as it runs.
 * This blocks the screen saver, display power-off and system sleep without
 * changing any of the user's power settings.
 *
 * Press Ctrl+C to quit; normal power behavior is restored on exit (and is
 * also released automatically by Windows if the process is killed).
 *
 * Build (Visual Studio Developer Command Prompt):
 *     cl /nologo /W4 /O2 nosleep.c /Fe:nosleep.exe
 *
 * Build (MinGW-w64):
 *     gcc -Wall -Wextra -O2 nosleep.c -o nosleep.exe
 *
 * Or simply run: build.bat  (it finds cl.exe or gcc.exe automatically)
 */

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define APP_NAME    "NoSleep"
#define APP_VERSION "1.0"

/* Process exit codes. */
#define EXIT_OK       0
#define EXIT_USAGE    1
#define EXIT_API_FAIL 2

/* Sanity cap for the duration argument: 100000 minutes ~ 69 days. */
#define MAX_MINUTES 100000L

static HANDLE g_stop_event = NULL;

/*
 * Called by Windows on Ctrl+C, Ctrl+Break, console close, logoff, etc.
 * We treat every console event as "please stop". Returning TRUE keeps the
 * process alive so main() can restore the execution state cleanly. (Even
 * on a hard kill the request is released when the process dies.)
 */
static BOOL WINAPI console_ctrl_handler(DWORD ctrl_type)
{
    (void)ctrl_type;
    if (g_stop_event != NULL) {
        SetEvent(g_stop_event);
    }
    return TRUE;
}

static void print_usage(FILE *out)
{
    fprintf(out,
        APP_NAME " " APP_VERSION " - keep your laptop awake\n"
        "\n"
        "Usage: nosleep [minutes] [-d | -s]\n"
        "\n"
        "  minutes   stop automatically after this many minutes\n"
        "  -d        block only the screen saver / display power-off,\n"
        "            allow the system to sleep\n"
        "  -s        block only system sleep, allow the screen saver\n"
        "\n"
        "With no options, both the display and the system are kept awake\n"
        "until Ctrl+C is pressed.\n"
        "\n"
        "Examples:\n"
        "  nosleep        awake until Ctrl+C\n"
        "  nosleep 90     awake for 90 minutes\n"
        "  nosleep -d     screen saver blocked, sleep allowed\n");
}

/* Format seconds as HH:MM:SS. */
static void format_hms(long seconds, char *buf, size_t cap)
{
    long h = seconds / 3600;
    long m = (seconds % 3600) / 60;
    long s = seconds % 60;
    snprintf(buf, cap, "%02ld:%02ld:%02ld", h, m, s);
}

int main(int argc, char *argv[])
{
    BOOL block_display = TRUE;   /* screen saver + display power-off */
    BOOL block_system = TRUE;    /* sleep + hibernate                */
    long minutes = 0;            /* 0 = until stopped                */
    long seconds_left;
    BOOL stopped = FALSE;
    ULONGLONG start_ms;
    int i;

    /* ---------------- command line ---------------- */

    for (i = 1; i < argc; ++i) {
        const char *arg = argv[i];

        if (strcmp(arg, "-h") == 0 || strcmp(arg, "--help") == 0 ||
            strcmp(arg, "/?") == 0) {
            print_usage(stdout);
            return EXIT_OK;
        }
        if (strcmp(arg, "-d") == 0 || strcmp(arg, "--display-only") == 0) {
            block_display = TRUE;
            block_system = FALSE;
            continue;
        }
        if (strcmp(arg, "-s") == 0 || strcmp(arg, "--system-only") == 0) {
            block_display = FALSE;
            block_system = TRUE;
            continue;
        }

        /* Anything else must be the duration in minutes. */
        {
            char *end = NULL;
            long value = strtol(arg, &end, 10);

            if (end == arg || *end != '\0' || value <= 0 ||
                value > MAX_MINUTES || minutes > 0) {
                fprintf(stderr,
                        "error: bad or duplicate argument '%s'\n\n", arg);
                print_usage(stderr);
                return EXIT_USAGE;
            }
            minutes = value;
        }
    }

    /* ---------------- set up stop signaling ---------------- */

    g_stop_event = CreateEvent(NULL, TRUE, FALSE, NULL);
    if (g_stop_event == NULL) {
        fprintf(stderr, "error: CreateEvent failed (error %lu)\n",
                (unsigned long)GetLastError());
        return EXIT_API_FAIL;
    }

    /* ---------------- ask Windows to stay awake ---------------- */

    {
        EXECUTION_STATE flags = ES_CONTINUOUS;

        if (block_display) {
            flags |= ES_DISPLAY_REQUIRED;
        }
        if (block_system) {
            flags |= ES_SYSTEM_REQUIRED;
        }

        /* ES_CONTINUOUS keeps the request alive until we clear it below,
           so a single call is enough - no periodic re-assertion needed. */
        if (SetThreadExecutionState(flags) == 0) {
            fprintf(stderr,
                    "error: SetThreadExecutionState failed (error %lu)\n",
                    (unsigned long)GetLastError());
            CloseHandle(g_stop_event);
            return EXIT_API_FAIL;
        }
    }

    if (!SetConsoleCtrlHandler(console_ctrl_handler, TRUE)) {
        /* Not fatal: Ctrl+C would then terminate us outright, which also
           releases the execution-state request. */
        fprintf(stderr, "warning: Ctrl+C handler could not be installed\n");
    }

    /* ---------------- banner ---------------- */

    printf(APP_NAME " " APP_VERSION " - keeping this machine awake\n");
    printf("  screen saver / display off : %s\n",
           block_display ? "blocked" : "allowed");
    printf("  system sleep / hibernate   : %s\n",
           block_system ? "blocked" : "allowed");
    if (minutes > 0) {
        printf("  duration                  : %ld minute(s)\n", minutes);
    } else {
        printf("  duration                  : until stopped\n");
    }
    printf("\n  press Ctrl+C to stop.\n\n");

    /* ---------------- main loop ---------------- */

    start_ms = GetTickCount64();
    seconds_left = (minutes > 0) ? minutes * 60L : -1L;

    for (;;) {
        char status[48];
        char hms[16];
        DWORD wait;

        if (seconds_left == 0) {
            break;                          /* requested duration elapsed */
        }

        if (seconds_left > 0) {
            format_hms(seconds_left, hms, sizeof(hms));
            snprintf(status, sizeof(status), "%s remaining", hms);
        } else {
            format_hms((long)((GetTickCount64() - start_ms) / 1000ULL),
                       hms, sizeof(hms));
            snprintf(status, sizeof(status), "%s elapsed", hms);
        }
        printf("\r  awake - %-40s", status);
        fflush(stdout);

        wait = WaitForSingleObject(g_stop_event, 1000);
        if (wait == WAIT_OBJECT_0) {
            stopped = TRUE;
            break;
        }
        if (wait == WAIT_FAILED) {
            break;                          /* cannot wait; bail out */
        }

        if (seconds_left > 0) {
            --seconds_left;
        }
    }

    /* ---------------- restore normal power behavior ---------------- */

    SetThreadExecutionState(ES_CONTINUOUS);
    CloseHandle(g_stop_event);
    g_stop_event = NULL;

    printf("\n%s - normal power behavior restored.\n",
           stopped ? "stopped by user" : "duration elapsed");
    return EXIT_OK;
}
