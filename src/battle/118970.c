#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad[0x2C];
    s32 unk2C;
} Unk118970;

extern s32 modelNodeNumber;
extern void DrawModelTreeMulti(s32);

void ModelMultiDrawHooked(Unk118970 *p) {
    modelNodeNumber = 0;
    njPushMatrixEx();
    (*(s32 (**)(s32, Unk118970 *, s32))njCnkMotionTransformXYZSlot)(0, p, 0);
    DrawModelTreeMulti(p->unk2C);
    (*(s32 (**)(void))njPopMatrixExSlot)();
}
