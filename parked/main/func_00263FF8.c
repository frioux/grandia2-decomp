/* score 610: the disc builds -2 and -1 with lui and ori, and schedules the fog stores earlier. */
#include "common.h"

typedef struct  {
    s32 tag;
    u8 pad4[0xC];
    f32 zNear;
    f32 zFar;
    f32 scale;
    s16 unused;
} FogPacket;
extern FogPacket thPacketBuffer;
extern f32 D_002E7170;
extern f32 D_002E7174;
extern u32 thPacketTexId;
extern u32 D_008459D8;
extern s32 D_00845C74;
extern s16 thCurrentScreenPacket;
extern s32 thCurrentEasyLightPacket;
extern s32 thCurrentLightPacket;
extern s32 D_00845C6C;
extern s32 D_00845C70;
extern void vifUnpackBegin(void);
extern void vifUnpackAddQwords(void *, s32);
extern void vifUnpackEnd(s32);
extern void vifAddFlusha(void);
extern void vifAddMscnt(void);

void thDrawFrameStart(void) {
    f32 zFar = D_002E7170;
    f32 zNear = D_002E7174;
    FogPacket *p = &thPacketBuffer;
    thPacketBuffer.tag = 0x2A;
    p->zFar = zFar;
    p->zNear = zNear;
    p->scale = 1.0f / (zFar - zNear);
    p->unused = -0x800;
    thPacketTexId = 0xFFFFFFFE;
    D_008459D8 = 0xFFFFFFFF;
    D_00845C74 = 2;
    thCurrentEasyLightPacket = 0;
    thCurrentLightPacket = 0;
    thCurrentScreenPacket = 0;
    D_00845C70 = 2;
    D_00845C6C = 2;
    vifUnpackBegin();
    vifUnpackAddQwords(p, 2);
    vifUnpackEnd(0x6C);
    vifAddFlusha();
    vifAddMscnt();
}
