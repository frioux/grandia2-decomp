/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

s32 _scePrintfDoubleToInt(s32);
void _sceSioPrintf(const char *, ...);
s32 __fixunsdfdi(double);
extern void (*_scePrintfPutchar)(s32);
void _scePrintfDouble(double x) {
    s32 e;
    s32 n;

    e = 0;
    if (x < 0.0) {
        x = 0.0 - x;
        _scePrintfPutchar('-');
    }
    if (x < 0.1) {
        while (x < 0.1) {
            e--;
            x = x * 10.0;
        }
    } else if (x >= 1.0) {
        while (x >= 1.0) {
            e++;
            x = x / 10.0;
        }
    }
    n = _scePrintfDoubleToInt(__fixunsdfdi(x * 1000000.0));
    _sceSioPrintf(STR_00401160, n);
    if (e >= 0) {
        _sceSioPrintf(STR_00401168, e);
    } else {
        _sceSioPrintf(STR_00401170, e);
    }
}
