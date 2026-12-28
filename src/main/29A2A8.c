/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

typedef char *va_list;
s32 vfprintf(void *, const char *, va_list);

s32 fprintf(void *fp, const char *fmt, ...) {
    s32 ret;
    va_list ap;

    ap = ((va_list) __builtin_next_arg(fmt) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8));
    ret = vfprintf(fp, fmt, ap);
    return ret;
}
