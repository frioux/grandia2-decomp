#include "common.h"

extern char D_0040D250[];
extern void vsprintf(char *, const char *, void *);
extern void func_0025AC50(s32, char *);

void func_0025AD40(s32 pos, const char *fmt, ...) {
    /* EABI va_start: the six registers left after pos and fmt were saved */
    char *args = (char *)__builtin_next_arg(fmt) - (8 - 2) * 8;

    vsprintf(D_0040D250, fmt, args);
    func_0025AC50(pos, D_0040D250);
}
