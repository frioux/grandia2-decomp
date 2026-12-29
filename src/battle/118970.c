#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad[0x2C];
    s32 unk2C;
} Unk118970;

extern s32 D_0016CC90;
extern void DrawModelTreeMulti(s32);

void func_00118970(Unk118970 *p) {
    D_0016CC90 = 0;
    njPushMatrixEx();
    (*(s32 (**)(s32, Unk118970 *, s32))njCnkMotionTransformXYZSlot)(0, p, 0);
    DrawModelTreeMulti(p->unk2C);
    (*(s32 (**)(void))njPopMatrixExSlot)();
}
