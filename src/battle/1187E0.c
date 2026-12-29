#include "common.h"
#include "battle.h"
#include "slots.h"

extern s32 modelNodeNumber;
extern void DrawModelTree(s32);
typedef struct {
    u8 pad[0x2C];
    s32 unk2C;
} Unk1187E0;

void ModelDrawHooked(Unk1187E0 *p) {
    modelNodeNumber = 0;
    njPushMatrixEx();
    njCnkMotionTransformXYZ(0, p, 0);
    DrawModelTree(p->unk2C);
    (*(s32 (**)(void))njPopMatrixExSlot)();
}
