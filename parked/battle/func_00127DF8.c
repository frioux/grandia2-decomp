#include "common.h"

typedef struct {
    u8 pad0[0x48];
    s32 index;
} Unk1656E8;

typedef struct {
    f32 x, y, z;
    u8 padC[0x254 - 0xC];
} Unk161B98;

typedef struct {
    u8 pad0[0x28];
    s32 angle;
    u8 pad2C[0x254 - 0x2C];
} Unk161BB0;

typedef struct {
    u8 pad0[0x34];
    f32 x;
    f32 unk38;
    f32 z;
    u8 pad40[0xC];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    f32 unk58;
    u8 pad5C[0x1C];
    s32 turn;
} Unk127DF8;

typedef struct {
    u8 pad0[0x30];
    s32 angle;
} Unk127DF8Cam;

extern Unk1656E8 D_001656E8;
extern Unk161B98 D_00161B98[];

void func_00127DF8(Unk127DF8 *p, Unk127DF8Cam *cam) {
    s32 delta;

    p->unk4C = 0x4000;
    p->unk54 = 0;
    p->unk38 = 100.0f;
    p->unk58 = 256.0f;
    p->x = D_00161B98[D_001656E8.index].x;
    p->z = D_00161B98[D_001656E8.index].z;
    delta = (((Unk161BB0 *)D_00161B98)[D_001656E8.index].angle - cam->angle) & 0xFFFF;
    if (delta >= 0x1001 && delta < 0xF000) {
        if (delta > 0x8000) {
            delta -= 0xF000;
        } else {
            delta -= 0x1000;
        }
        p->turn += (s32)((delta - p->turn) * 0.05f);
        p->turn = (p->turn < 0 ? p->turn + 3 : p->turn) >> 2;
        p->unk50 = cam->angle + p->turn;
    }
}
