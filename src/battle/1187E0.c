#include "common.h"
#include "battle.h"
#include "slots.h"

extern s32 D_0016CC90;
extern void DrawModelTree(s32);
typedef struct {
    u8 pad[0x2C];
    s32 unk2C;
} Unk1187E0;

void func_001187E0(Unk1187E0 *p) {
    D_0016CC90 = 0;
    njPushMatrixEx();
    njCnkMotionTransformXYZ(0, p, 0);
    DrawModelTree(p->unk2C);
    (*(s32 (**)(void))njPopMatrixExSlot)();
}
