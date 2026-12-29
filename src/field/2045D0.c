#include "common.h"
#include "field_stream.h"
#include "slots.h"

void McWorkReset(s32 slot) {
    FieldStream *stream = &gMcWork[slot];

    stream->unk8 = 0;
    stream->unkC = 0;
    stream->unk10 = 0;
    stream->command = 0;
    stream->done = 0;
    stream->buffer = NULL;
    ((s32 (*)(void *, s32, s32))*(s32 *)memsetSlot)(stream->status, 0, sizeof(stream->status));
}
