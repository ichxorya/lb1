/* The runtime of `make hybrid`: tools/hybrid.py links this into its copy of the
   exe. It logs the first call of every stub and undecompiled function (or, with
   --crash, stops at an undecompiled one) and names the function a crash
   happened in. No CRT: it may only use what the game itself imports. */
#define _WIN32_WINNT 0x0501
#include <windows.h>

struct Watch {
  BYTE *entry;
  const char *text;
  DWORD crash;
  BYTE head[8]; /* the 5 bytes the entry has once it was called */
};

struct Range {
  DWORD lo, hi;
  const char *text;
}; /* sorted by lo */

extern const char lb1_log_path[]; /* hybrid.py defines it */

static struct Range *ranges;
static DWORD nranges;
static HANDLE logfile = INVALID_HANDLE_VALUE;

static void append(const char *s) {
  DWORD n = 0, done;
  if (logfile == INVALID_HANDLE_VALUE) {
    logfile = CreateFileA(lb1_log_path, GENERIC_WRITE, FILE_SHARE_READ, 0,
                          OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (logfile == INVALID_HANDLE_VALUE)
      return;
    SetFilePointer(logfile, 0, 0, FILE_END);
  }
  while (s[n])
    n++;
  WriteFile(logfile, s, n, &done, 0);
}

static void stop(const char *title, const char *text) {
  MessageBoxA(0, text, title, MB_ICONERROR | MB_SYSTEMMODAL);
  TerminateProcess(GetCurrentProcess(), 1);
}

/* Called by the trampoline in front of a function: write its entry, so it is
   logged once and then runs at full speed. */
void __cdecl lb1_first_call(struct Watch *w) {
  DWORD error = GetLastError(); /* the caller may be about to read it */
  if (w->crash)
    stop("LB1: not decompiled yet", w->text);
  *(DWORD *)w->entry = *(DWORD *)w->head;
  w->entry[4] = w->head[4];
  append(w->text);
  append("\r\n");
  SetLastError(error);
}

static const char *range_text(DWORD a) {
  DWORD lo = 0, hi = nranges;
  while (lo < hi) {
    DWORD mid = (lo + hi) / 2;
    if (a < ranges[mid].lo)
      hi = mid;
    else if (a >= ranges[mid].hi)
      lo = mid + 1;
    else
      return ranges[mid].text;
  }
  return 0;
}

static void hex(char *out, DWORD v) {
  int i;
  for (i = 7; i >= 0; i--, v >>= 4)
    out[i] = "0123456789abcdef"[v & 15];
}

/* The functions the stack at sp has addresses in, nearest first: who was
   calling. Stale words show up too. */
static void callers(DWORD sp) {
  const NT_TIB *tib = (const NT_TIB *)NtCurrentTeb();
  const char *last = 0;
  int found = 0;
  if (sp < (DWORD)tib->StackLimit)
    return;
  /* the whole stack: one frame can be many KB of locals */
  for (; sp < (DWORD)tib->StackBase && found < 8; sp += 4) {
    const char *text = range_text(*(const DWORD *)sp);
    if (text && text != last) {
      append("  from ");
      append(text);
      append("\r\n");
      last = text;
      found++;
    }
  }
}

static LONG CALLBACK on_fault(EXCEPTION_POINTERS *x) {
  static char where[] = " eip=00000000\r\n";
  DWORD code = x->ExceptionRecord->ExceptionCode, eip = x->ContextRecord->Eip;
  const IMAGE_DOS_HEADER *dos = (const IMAGE_DOS_HEADER *)0x400000;
  const char *text;

  if (code != EXCEPTION_ACCESS_VIOLATION &&
      code != EXCEPTION_INT_DIVIDE_BY_ZERO && code != EXCEPTION_BREAKPOINT)
    return EXCEPTION_CONTINUE_SEARCH;

  text = range_text(eip);
  if (!text) {
    const IMAGE_NT_HEADERS *nt =
        (const IMAGE_NT_HEADERS *)(0x400000 + dos->e_lfanew);
    const NT_TIB *tib = (const NT_TIB *)NtCurrentTeb();
    DWORD low = (DWORD)tib->StackLimit, top = (DWORD)tib->StackBase;
    /* a wild jump: into the image, onto the stack or through null. A fault
       inside a DLL may be one it handles itself */
    if (eip < 0x10000 || (eip >= low && eip < top) ||
        (eip >= 0x400000 && eip < 0x400000 + nt->OptionalHeader.SizeOfImage)) {
      DWORD sp = x->ContextRecord->Esp;
      int i;
      for (i = 0; i < 64 && sp >= low && sp < top && !text; i++, sp += 4)
        text = range_text(*(const DWORD *)sp);
      if (!text)
        text = "?"; /* a broken stack names nothing: log eip all the same */
    }
  }
  if (!text)
    return EXCEPTION_CONTINUE_SEARCH;

  append("crash ");
  append(text);
  hex(where + 5, eip);
  append(where);
  callers(x->ContextRecord->Esp);
  if (*text != '?')
    stop("LB1: crashed in", text);
  return EXCEPTION_CONTINUE_SEARCH;
}

typedef PVOID(WINAPI *AddHandler)(ULONG, PVECTORED_EXCEPTION_HANDLER);

/* Run before the exe's own entry point. */
void __cdecl lb1_init(struct Range *table, DWORD count) {
  ranges = table;
  nranges = count;
  /* not among the game's imports */
  ((AddHandler)GetProcAddress(GetModuleHandleA("kernel32.dll"),
                              "AddVectoredExceptionHandler"))(1, on_fault);
}
