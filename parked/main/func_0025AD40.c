/* not scored: includes <stdarg.h>, which the fast tools do not have. */
#include "common.h"

#include <stdarg.h>
extern char D_0040D250[];
extern void func_002A04D0(char *, const char *, va_list);
extern void func_0025AC50(s32, char *);

void func_0025AD40(s32 a, const char *format, ...) {
    va_list args;

    va_start(args, format);
    func_002A04D0(D_0040D250, format, args);
    func_0025AC50(a, D_0040D250);
}

