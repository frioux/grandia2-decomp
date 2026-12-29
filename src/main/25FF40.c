#include "common.h"

extern u64 gsClearColorReg[];

void gsSetClearColor(u8 r, u8 g, u8 b, u8 a) {
    u64 c = (u64) r | ((u64) g << 8) | ((u64) b << 16) | ((u64) a << 24) | ((u64) 0x3F800000 << 32);
    gsClearColorReg[0] = c;
    gsClearColorReg[30] = c;
}
