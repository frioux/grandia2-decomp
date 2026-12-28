/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void _sceKputsPutChar(s32);
void _sceVprintf(char *, char *);
void scePrintf(s32, ...);
typedef char *va_list;
extern void (*_scePrintfPutchar)(s32);
void scePrintf(s32 arg0, ...) {
    va_list ap;
    void (*old)(s32);

    old = _scePrintfPutchar;
    _scePrintfPutchar = _sceKputsPutChar;
    (ap = ((va_list)__builtin_next_arg( arg0) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8)));
    _sceVprintf(arg0, ap);
    _scePrintfPutchar = old;
}
