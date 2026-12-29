#include "common.h"

typedef struct {
    u8 pad0[0x8];
    f32 unk8;
    f32 unkC;
    f32 unk10;
} S226C40_arg0;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} S226C40_arg1;

void ObjGetPositionGuest(S226C40_arg0 *arg0, S226C40_arg1 *arg1) {
    arg1->unk0 = arg0->unk8;
    arg1->unk4 = arg0->unkC;
    arg1->unk8 = arg0->unk10;
}

void ObjGetPositionXYZGuest(S226C40_arg0 *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = arg0->unk8;
    *arg2 = arg0->unkC;
    *arg3 = arg0->unk10;
}
