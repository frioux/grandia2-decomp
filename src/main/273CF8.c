#include "common.h"

extern s32 func_00271FF0(u32 *);
extern s32 BtlChrTexRemap(u32);

u32 func_00273CF8(u32 *t) {
    u32 size = t[0xC / 4];

    if (func_00271FF0(t) != 0) {
        return size;
    }
    if (BtlChrTexRemap(t[0]) != 0) {
        return size;
    }
    return size >> 1;
}

u32 func_00273D48(u32 *t) {
    u32 size = t[0x10 / 4];

    if (func_00271FF0(t) != 0) {
        return size;
    }
    if (BtlChrTexRemap(t[0]) != 0) {
        return size;
    }
    return size >> 1;
}
