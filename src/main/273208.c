#include "common.h"

extern void njMemCopy16(s32, s32, s32);
extern s32 func_002731A8();

s32 func_00273208(s32 arg0, s32 arg1) {
    s32 entry;
    entry = func_002731A8();
    if (entry != 0) {
        njMemCopy16(entry, arg1, 0x400);
    }
    return entry;
}
