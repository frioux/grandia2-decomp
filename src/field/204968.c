#include "common.h"
#include "field_stream.h"
#include "slots.h"

s32 McProgressCallback(s32 slot, s32 arg1, s32 a, s32 b) {
    FieldStream *stream = &gMcWork[slot];

    stream->unk8 = b >= a ? a : b;
    stream->unkC = b;
    stream->unk10 = arg1;
    return 0;
}

void McFormat(s32 slot) {
    mcFormatStart(slot, 0, 0, 0, 0);
}
