/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern void _sceSioPutRawChar();

void _sceSioPutChar(s32 arg0) {
    if (arg0 == 0xA) {
        _sceSioPutRawChar(0xD);
        _sceSioPutRawChar(0xA);
        return;
    }
    _sceSioPutRawChar();
}
