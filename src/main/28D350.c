#include "common.h"

void _extraBitInformation(void);
void _flushBuffer(u32);
u32 _getBits(s32);
void _extraBitInformation(void) {
    while (_getBits(1) != 0) {
        _flushBuffer(8);
    }
}
