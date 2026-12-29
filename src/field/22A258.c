#include "common.h"

typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
} S22A258_arg0;

typedef struct {
    f32 unk0;
    f32 unk4;
} S22A258_arg1;

void GphWipeShardSet(S22A258_arg0 *arg0, S22A258_arg1 *arg1, S22A258_arg1 *arg2, S22A258_arg1 *arg3) {
    arg0->unk0 = 1;
    arg0->unk4 = (f32) arg1->unk0;
    arg0->unk8 = arg1->unk4;
    arg0->unkC = (f32) arg2->unk0;
    arg0->unk10 = arg2->unk4;
    arg0->unk14 = (f32) arg3->unk0;
    arg0->unk18 = arg3->unk4;
}
