#include "common.h"

s32 _sceSifLoadElfPart(s32, s32, s32 *, s32);
s64 sceSifLoadElf(s32, s32);
extern u8 _sceSifLoadAllSecStr[];
s64 sceSifLoadElf(s32 arg0, s32 arg1) {
    return _sceSifLoadElfPart(arg0, _sceSifLoadAllSecStr, arg1, 1);
}
