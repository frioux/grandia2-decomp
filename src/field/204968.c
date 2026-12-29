#include "common.h"
#include "field_stream.h"

s32 func_00204968(s32 slot, s32 arg1, s32 a, s32 b) {
    FieldStream *stream = &D_002395B4[slot];

    stream->unk8 = b >= a ? a : b;
    stream->unkC = b;
    stream->unk10 = arg1;
    return 0;
}

void func_002049A0(s32 slot) {
    (*(void (**)(s32, s32, s32, s32, s32))0x100234)(slot, 0, 0, 0, 0);
}
