#include "common.h"

extern char D_0040D250[];
extern void func_002A04D0(char *, const char *, void *);
extern void func_0025AC50(s32, char *);

void func_0025AD40(s32 pos, const char *fmt, ...) {
    /* EABI va_start: the six registers left after pos and fmt were saved */
    char *args = (char *)__builtin_next_arg(fmt) - (8 - 2) * 8;

    func_002A04D0(D_0040D250, fmt, args);
    func_0025AC50(pos, D_0040D250);
}
