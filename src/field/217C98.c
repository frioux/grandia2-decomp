#include "common.h"

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    f32 unk8;
    f32 unkC;
} S217C98_arg0;

typedef struct {
    f32 unk0;
} S217C98_arg1;

void LightGetPositionDraw(S217C98_arg0 *arg0, S217C98_arg1 *arg1) {
    if (arg1) {
        arg1->unk0 = (f32) (arg0->unk4);
    } else {
        arg1->unk0 = (f32) (arg0->unk4);
    }
    arg1 = (u8 *) ((u8 *) arg1 + 4);
    do {
        arg1->unk0 = (f32) (arg0->unk8);
        *((f32 *) ((u8 *) arg1 + 4)) = (f32) (arg0->unkC);
    }
    while (0); /* matching quirk */
}
