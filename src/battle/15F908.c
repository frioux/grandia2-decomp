#include "common.h"

void UtilWriteU32LE(u8 *p, s32 offset, u32 value) {
    if (p == 0) {
        return;
    }
    p += offset;
    p[1] = value >> 8;
    p[2] = value >> 16;
    p[0] = value;
    p[3] = value >> 24;
}
