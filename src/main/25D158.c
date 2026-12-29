#include "common.h"

extern s32 D_002E7510;
extern f32 njScreen[];
extern void thScreenPacketUpdate(void);

void func_0025D158(s32 value) {
    D_002E7510 = value;
}

void njSetScreen(f32 *src) {
    njScreen[0] = src[0];
    njScreen[3] = src[3];
    njScreen[4] = src[4];
    thScreenPacketUpdate();
}

void njSetScreenDist(f32 a) {
    njScreen[0] = a;
    thScreenPacketUpdate();
}
