#include "common.h"

extern char njPrintWork[];
extern void vsprintf(char *, const char *, void *);
extern void njPrintAdd(s32, char *);

void njPrint(s32 pos, const char *fmt, ...) {
    /* EABI va_start: the six registers left after pos and fmt were saved */
    char *args = (char *)__builtin_next_arg(fmt) - (8 - 2) * 8;

    vsprintf(njPrintWork, fmt, args);
    njPrintAdd(pos, njPrintWork);
}
