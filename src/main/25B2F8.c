#include "common.h"

extern void thMtxFromQuat(u8 *, s32);
extern s32 njMultiMatrix(s32, u8 *);

void njQuaternion(s32 a) {
    u8 buffer[64];

    thMtxFromQuat(buffer, a);
    njMultiMatrix(0, buffer);
}
