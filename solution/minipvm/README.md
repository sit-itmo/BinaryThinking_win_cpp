# MiniPVM (x86-64)

Educational mixed native/virtual execution example: two explicit UD2 sites,
handled by Windows VEH or Linux SIGILL. The virtual instructions operate on
saved RAX, use unsigned 64-bit arithmetic, and leave saved flags unchanged.
Only two statically declared instruction addresses are accepted. No dynamic
code, external bytecode, executable allocations, or binary modifications.

## Linux x86-64 (GCC/glibc)

```sh
gcc -std=c99 -O2 -Wall -Wextra -Werror minipvm.c mixed_linux.S -o minipvm
./minipvm
```

## Windows x64 (MSVC)

From an x64 Native Tools Command Prompt:

```bat
ml64 /nologo /c /Fo:mixed_windows.obj mixed_windows.asm
cl /nologo /W4 /O2 /TC minipvm.c mixed_windows.obj /Fe:minipvm.exe
minipvm.exe
```

Expected first line: `x=5 result=62 expected=62 OK`. Five cases are tested.
Linux implementation requires a default SIGILL disposition and is a standalone
single-threaded example. Unknown SIGILL restores the default action and
re-raises; Windows returns CONTINUE_SEARCH for unknown exceptions.
The code is intentionally platform-specific, not portable ISO C signal recovery.
The Windows assembly function is a leaf with no stack or nonvolatile register
changes. No unwind metadata is required for this leaf.

A debugger may stop on the expected UD2 before the handler receives it.
GDB: `handle SIGILL nostop noprint pass` (only for this demo).
