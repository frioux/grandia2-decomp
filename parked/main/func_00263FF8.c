#include "common.h"

typedef struct {
    s32 tag;
    u8 pad4[0xC];
    f32 zFar = D_002E7170;
    f32 zNear = D_002E7174;
    FogPacket *p = &D_00820F80;

    D_00820F80.tag = 0x2A;
//P
    p->zNear = zNear;
    p->zFar = zFar;
    p->scale = 1.0f / (zFar - zNear);
    p->unused = 0;
//E
//P
    D_008459D4 = -2;
    D_008459D8 = -1;
    D_00845C74 = 2;
    D_00845C68 = 0;
    D_00855780 = 0;
    D_008554F8 = 0;
    D_00845C6C = 2;
    D_00845C70 = 2;
//E
    func_002605A0();
    func_002605C8(p, 2);
    func_00260828(0x6C);
    func_00260408();
    func_002603B8();
}
