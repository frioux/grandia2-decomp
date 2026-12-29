#include "common.h"

typedef union  {
    s32 i;
    f32 f;
} Word;
extern Word thPacketBuffer[];
extern f32 thFogTableEnd;
extern f32 thFogTableStart;
extern u32 thPacketTexId;
extern u32 thPacketClutId;
extern s32 D_00845C74;
extern s32 thCurrentScreenPacket;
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
    Word *p = thPacketBuffer;
    f32 zNear;
    f32 zFar;
    float new_var;
    f32 scale;
    zFar = thFogTableEnd;
    zNear = thFogTableStart;
    new_var = zFar - zNear;
    scale = new_var;
    scale = 1.0f / scale;
    ((f32 *) p)[4] = zNear;
    ((f32 *) p)[5] = zFar;
    ((f32 *) p)[6] = scale;
    ((f32 *) p)[7] = 0;
    thPacketTexId = 0xFFFFFFFE;
    thPacketClutId = 0xFFFFFFFF;
    thCurrentScreenPacket = 0;
    thCurrentEasyLightPacket = 0;
    thCurrentLightPacket = 0;
    ((f32 *) p)[6] = scale;
    D_00845C6C = 2;
    D_00845C70 = 2;
    D_00845C74 = 2;
    p->i = 0x2A;
    vifUnpackBegin();
    vifUnpackAddQwords(p, 2);
    vifUnpackEnd(0x6C);
    vifAddFlusha();
    vifAddMscnt();
}
