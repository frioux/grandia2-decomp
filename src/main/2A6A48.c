/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void _sceSioPrintf(s32, ...);
void _sceVprintf(char *, char *);
typedef char *va_list;
void _sceSioPrintf(s32 arg0, ...) {
    va_list ap;

    (ap = ((va_list)__builtin_next_arg( arg0) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8)));
    _sceVprintf(arg0, ap);
}
