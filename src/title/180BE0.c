#include "common.h"

extern s32 FldIntToDigits();
extern s32 func_0017DD98();
extern void func_00181A08(f32 *, s32, f32, u32);

void func_00180BE0(s32 value, f32 *pos, s32 kind, u8 width, f32 z) {
    u8 digits[16];
    s32 n;
    s32 pad;
    s32 i;
    u8 *p = digits;

    switch (kind) {
    case 0:
        n = FldIntToDigits(value, p, width);
        break;
    case 1:
    case 2:
        n = func_0017DD98(value, p, width);
        break;
    }
    pad = width - n;
    if (kind == 2) {
        for (i = 0; i < pad; i++) {
            func_00181A08(pos, 0, z, 0x22);
            *pos += 12.0f;
        }
    } else {
        *pos += pad * 12.0f;
    }
    if (pad < width) {
        pad = width - pad;
        do {
            func_00181A08(pos, *p, z, 0x22);
            pad--;
            p++;
            *pos += 12.0f;
        } while (pad != 0);
    }
}
