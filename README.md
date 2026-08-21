# NoSleep

A tiny Windows utility that keeps your laptop awake — no screen saver, no
display power-off, no sleep, no hibernate — for as long as it runs. It can
also jiggle the mouse by an invisible pixel to keep input-based "presence"
(such as chat apps) looking active.

It is a single C file with **zero dependencies**, builds with the free
Microsoft or MinGW compilers in seconds, and needs **no administrator
privileges** to build or run.

---

## Table of contents

1. [Do I need admin rights?](#do-i-need-admin-rights)
2. [Requirements](#requirements)
3. [How to build](#how-to-build)
   - [Option A — Visual Studio (MSVC)](#option-a--visual-studio-msvc)
   - [Option B — MSYS2 / MinGW-w64](#option-b--msys2--mingw-w64)
   - [Option C — WinLibs (portable, no installer)](#option-c--winlibs-portable-no-installer)
4. [How to run](#how-to-run)
5. [Command-line reference](#command-line-reference)
6. [How it works](#how-it-works)
7. [Mouse jiggle mode (`-m`)](#mouse-jiggle-mode--m)
8. [Tips](#tips)
9. [Troubleshooting](#troubleshooting)
10. [Uninstalling](#uninstalling)

---

## Do I need admin rights?

**No.**

| Action | Admin required? |
|---|---|
| Running `nosleep.exe` | No — any standard user |
| Building with `build.bat` | No |
| Installing Visual Studio / Build Tools | Yes (installer, one time) |
| Installing MSYS2 (installer) | Yes (installer, one time) |
| Using WinLibs (portable zip) | No — just extract |

NoSleep works by calling [`SetThreadExecutionState`][msdn-stes], a Win32 API
available to every user-mode process. It does not modify power plans, group
policy, or the registry, and it does not install services or drivers. When
the process exits (even if killed), Windows automatically restores your
normal power behavior.

[msdn-stes]: https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-setthreadexecutionstate

## Requirements

- **Windows:** 10 or 11 (32- or 64-bit). Works on anything back to Vista.
- **To build:** one C compiler — either
  - Microsoft C compiler (`cl.exe`, part of Visual Studio or its free Build
    Tools), **or**
  - MinGW-w64 (`gcc.exe`, via MSYS2 or WinLibs).
- **To run:** nothing but the built `nosleep.exe`.

> **Coming from macOS/Linux?** You only need to copy two files to your
> Windows machine: `nosleep.c` and `build.bat` (this README is optional).
> The `.clangd` and `.verify/` items are editor helpers for non-Windows
> machines and are not used by the build.

## How to build

`build.bat` automatically detects which compiler you have (`cl` first, then
`gcc`) and produces `nosleep.exe` in the current folder. Pick **one** of the
three routes below.

### Option A — Visual Studio (MSVC)

1. **Install the compiler** (one time):
   - Full IDE: [Visual Studio 2022 Community][vs] (free), or
   - Smaller download: [Build Tools for Visual Studio 2022][vsbt] (no IDE).
   - In either installer, check the workload **"Desktop development with C++"**.
   - The *installer* needs admin rights; using the compiler afterwards does not.

2. **Open the right command prompt:**
   Press the Start button and type **`x64 Native Tools Command Prompt for VS 2022`**
   (do **not** use a plain `cmd` or PowerShell window — `cl.exe` is only on
   the PATH in the developer prompt).

3. **Go to the project folder:**
   ```bat
   cd C:\path\to\NoSleep
   ```

4. **Build:**
   ```bat
   build.bat
   ```
   You should see `Done: nosleep.exe`.

   *Manual equivalent:* `cl /nologo /W4 /O2 /MT nosleep.c /Fe:nosleep.exe`
   (`/MT` links the C runtime into the exe so it runs on any Windows machine
   without the VC++ redistributable.)

[vs]: https://visualstudio.microsoft.com/vs/community/
[vsbt]: https://visualstudio.microsoft.com/downloads/#build-tools-for-visual-studio-2022

### Option B — MSYS2 / MinGW-w64

1. **Install MSYS2** (one time): download from <https://www.msys2.org> and
   run the installer (or `winget install MSYS2.MSYS2`).

2. **Install the compiler:** open the **MSYS2 UCRT64** shell from the Start
   menu (the name matters — *UCRT64*, not plain *MSYS*), then:
   ```sh
   pacman -S mingw-w64-ucrt-x86_64-gcc
   ```

3. **Build:** in that same UCRT64 shell:
   ```sh
   cd /c/path/to/NoSleep
   gcc -Wall -Wextra -O2 nosleep.c -o nosleep.exe
   ```

4. *(Optional, to use `build.bat` from plain `cmd`):* add `C:\msys64\ucrt64\bin`
   to your PATH (Settings → System → About → Advanced system settings →
   Environment Variables → edit `Path`), open a **new** `cmd` window, then:
   ```bat
   cd C:\path\to\NoSleep
   build.bat
   ```

### Option C — WinLibs (portable, no installer)

1. Download the **WinLibs** GCC zip from <https://winlibs.com> (choose a
   UCRT, x86_64 build) and extract it anywhere, e.g. `C:\winlibs`.

2. Add `C:\winlibs\mingw64\bin` to your PATH (see step 4 of Option B).

3. Open a **new** `cmd` window and build:
   ```bat
   cd C:\path\to\NoSleep
   build.bat
   ```

## How to run

Open `cmd`, go to the folder, and start it:

```bat
cd C:\path\to\NoSleep
nosleep.exe
```

You will see:

```
NoSleep 1.0 - keeping this machine awake
  screen saver / display off : blocked
  system sleep / hibernate   : blocked
  duration                   : until stopped

  press Ctrl+C to stop.

  awake - 00:04:17 elapsed
```

While this window is open, your laptop will not start the screen saver,
turn off the display, sleep, or hibernate.

**To stop:** press **Ctrl+C** in the window (or simply close the window).
Power behavior is restored immediately.

**Double-clicking `nosleep.exe` also works** — a console window opens and
stays awake until you close it. You can minimize it to the taskbar.

## Command-line reference

```
Usage: nosleep [minutes] [-d | -s] [-m] [--mouse-interval secs]

  minutes               stop automatically after this many minutes
  -d, --display-only    block only the screen saver / display power-off,
                        allow the system to sleep
  -s, --system-only     block only system sleep, allow the screen saver
  -m, --mouse           also move the mouse one pixel at intervals
                        (real input - keeps chat apps "available")
  --mouse-interval secs seconds between mouse moves (default 30)
  -h, --help            show this help
```

| Example | Effect |
|---|---|
| `nosleep` | Awake until Ctrl+C (blocks screen saver **and** sleep) |
| `nosleep 90` | Awake for 90 minutes, then stops by itself |
| `nosleep -d` | Screen saver/display-off blocked; system may sleep |
| `nosleep -s` | Sleep blocked; screen saver may still run |
| `nosleep -m` | Awake + mouse jiggle every 30 s while you are idle |
| `nosleep -m --mouse-interval 10` | Mouse jiggle every 10 s |
| `nosleep -h` | Built-in help |

Exit codes: `0` success, `1` bad arguments, `2` Windows API failure.

## How it works

NoSleep calls the Win32 API `SetThreadExecutionState` with
`ES_CONTINUOUS | ES_DISPLAY_REQUIRED | ES_SYSTEM_REQUIRED` — the same
mechanism video players and presentation software use:

- `ES_DISPLAY_REQUIRED` resets the display idle timer, which is what
  triggers the screen saver and display power-off.
- `ES_SYSTEM_REQUIRED` prevents idle sleep and hibernate.
- `ES_CONTINUOUS` keeps the request active until the program clears it on
  exit.

Because the request is owned by the process, Windows automatically revokes
it when the process terminates — even after a crash or `taskkill` — so it
can never leave your machine stuck awake.

## Mouse jiggle mode (`-m`)

For most purposes the execution-state method above is all you need. Some
software, however, only reacts to *real input* rather than system power
state. With `-m`, NoSleep additionally moves your mouse **one pixel right
and immediately back** (net movement: zero) via the Win32 `SendInput` API,
at an interval you choose (`--mouse-interval`, default 30 seconds).

Typical reasons to use it:

- **Chat/meeting presence** — Microsoft Teams, Slack and similar apps mark
  you "away" based on input idle time; execution state does not change that.
- **Policy-enforced screen savers** — corporate screen savers usually only
  reset on genuine input, which a jiggle provides.

Two safety behaviors are built in:

- **It only fires while you are idle.** NoSleep checks how long it has been
  since your last real input and skips the jiggle whenever you are actively
  typing or moving the mouse, so it never interferes with your work.
- **It fails softly.** If input injection is blocked, you get one warning
  and the rest of the keep-awake functionality continues unchanged.

Caveats: injected input is indistinguishable from real input in Windows'
input logs (it can show up in monitoring tools), and it cannot reach
windows running elevated as administrator while NoSleep itself runs
unelevated. If your employer monitors or prohibits such tools, respect
that.

## Tips

- **Start with Windows (optional):** put a shortcut to `nosleep.exe` in
  `shell:startup` (press Win+R, type `shell:startup`, Enter). NoSleep will
  then run at every logon. Use a duration argument (e.g.
  `nosleep.exe 120`) so it stops on its own after a couple of hours.
- **Keep the console open:** the effect lasts only while the process runs.
- **Presentation mode:** `nosleep -d` is handy for slideshows where you
  still want the machine to sleep later on battery.

## Troubleshooting

**`'cl' is not recognized` / `'gcc' is not recognized` when running build.bat**
You are not in a compiler-enabled shell. For MSVC use the *x64 Native Tools
Command Prompt for VS 2022*; for MinGW make sure the compiler's `bin`
folder is on PATH and open a **new** terminal afterwards.

**`build.bat` says "No C compiler found"**
Neither compiler is installed or on PATH. Follow Option A, B, or C above.

**`VCRUNTIME140.dll` not found when running the exe**
The exe was built with dynamic CRT linking. Build it as shown above with
`/MT` (the `build.bat` default), which embeds the runtime into the exe.

**Antivirus flags the exe**
Freshly compiled, unsigned executables occasionally trigger heuristic
warnings. Since you built it yourself from the single readable source file
`nosleep.c`, you can review everything it does and whitelist it in your AV.

**Screen saver still starts**
NoSleep blocks the standard Windows screen saver and power-off timers.
Policy-enforced screen savers usually only reset on *real input*, so try
`nosleep -m` (see [Mouse jiggle mode](#mouse-jiggle-mode--m)). If even
that is ignored by your organization's lockdown tooling, you would need
your IT department.

**Double-click closes instantly**
This happens only if arguments are invalid — read the flash message, or
run it from `cmd` to see the error. With valid arguments the window stays
open.

## Uninstalling

Close NoSleep if running, then delete the folder. Nothing else was
installed, registered, or modified.
