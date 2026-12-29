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
extern FogPacket D_00820F80;
extern f32 D_002E7170;
extern f32 D_002E7174;
extern u32 D_008459D4;
extern u32 D_008459D8;
extern s32 D_00845C74;
extern s16 D_00845C68;
extern s32 D_00855780;
extern s32 D_008554F8;
extern s32 D_00845C6C;
extern s32 D_00845C70;
extern void func_002605A0(void);
extern void func_002605C8(void *, s32);
extern void func_00260828(s32);
extern void func_00260408(void);
extern void func_002603B8(void);

void func_00263FF8(void) {
    f32 zFar = D_002E7170;
    f32 zNear = D_002E7174;
    FogPacket *p = &D_00820F80;
    D_00820F80.tag = 0x2A;
    p->zFar = zFar;
    p->zNear = zNear;
    p->scale = 1.0f / (zFar - zNear);
    p->unused = -0x800;
    D_008459D4 = 0xFFFFFFFE;
    D_008459D8 = 0xFFFFFFFF;
    D_00845C74 = 2;
    D_00855780 = 0;
    D_008554F8 = 0;
    D_00845C68 = 0;
    D_00845C70 = 2;
    D_00845C6C = 2;
    func_002605A0();
    func_002605C8(p, 2);
    func_00260828(0x6C);
    func_00260408();
    func_002603B8();
}
