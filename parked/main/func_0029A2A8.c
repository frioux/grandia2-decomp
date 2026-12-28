/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
/* score 135 */
#include "common.h"

void func_0029A2A8(s32, ...);
void vfprintf(char *, char *);
typedef char *va_list;
void func_0029A2A8(s32 arg0, ...) {
    va_list ap;

    (ap = ((va_list)__builtin_next_arg( arg0) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8)));
    vfprintf(arg0, ap);
}
