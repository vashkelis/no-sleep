/* Minimal Win32 stub header.
 *
 * Purpose: let clangd-based editors lint nosleep.c on non-Windows machines
 * (macOS/Linux), where the real windows.h from the Windows SDK does not
 * exist. On a real Windows build the stub is bypassed with include_next,
 * so the genuine SDK header is always used.
 */
#if defined(_WIN32)
#include_next <windows.h>
#else
#ifndef WIN32_STUB_H
#define WIN32_STUB_H

typedef unsigned long DWORD;
typedef unsigned int UINT;
typedef int BOOL;
typedef long LONG;
typedef unsigned long long ULONGLONG;
typedef DWORD EXECUTION_STATE;
typedef void *HANDLE;
typedef void *LPSECURITY_ATTRIBUTES;

#define WINAPI
#define TRUE  1
#define FALSE 0

#define WAIT_OBJECT_0 0
#define WAIT_TIMEOUT   258
#define WAIT_FAILED    0xFFFFFFFF
#define INFINITE       0xFFFFFFFF

#define ES_SYSTEM_REQUIRED   0x00000001
#define ES_DISPLAY_REQUIRED  0x00000002
#define ES_AWAYMODE_REQUIRED 0x00000040
#define ES_CONTINUOUS        0x80000000u

typedef BOOL (*PHANDLER_ROUTINE)(DWORD CtrlType);

DWORD          WINAPI GetLastError(void);
EXECUTION_STATE WINAPI SetThreadExecutionState(EXECUTION_STATE esFlags);
HANDLE WINAPI CreateEvent(LPSECURITY_ATTRIBUTES sa, BOOL bManualReset,
                          BOOL bInitialState, const char *lpName);
BOOL   WINAPI SetEvent(HANDLE hEvent);
DWORD  WINAPI WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds);
BOOL   WINAPI CloseHandle(HANDLE hObject);
ULONGLONG WINAPI GetTickCount64(void);
BOOL   WINAPI SetConsoleCtrlHandler(PHANDLER_ROUTINE HandlerRoutine,
                                    BOOL Add);
void   WINAPI Sleep(DWORD dwMilliseconds);

/* --- input injection (mouse jiggle) --- */

typedef struct tagMOUSEINPUT {
    LONG dx;
    LONG dy;
    DWORD mouseData;
    DWORD dwFlags;
    DWORD time;
    void *dwExtraInfo;
} MOUSEINPUT;

typedef struct tagINPUT {
    union {
        MOUSEINPUT mi;
    };
    DWORD type;
} INPUT, *LPINPUT;

typedef struct tagLASTINPUTINFO {
    UINT cbSize;
    DWORD dwTime;
} LASTINPUTINFO;

#define INPUT_MOUSE      0
#define MOUSEEVENTF_MOVE 0x0001

UINT  WINAPI SendInput(UINT cInputs, LPINPUT pInputs, int cbSize);
BOOL  WINAPI GetLastInputInfo(LASTINPUTINFO *plii);
DWORD WINAPI GetTickCount(void);

#endif /* WIN32_STUB_H */
#endif
