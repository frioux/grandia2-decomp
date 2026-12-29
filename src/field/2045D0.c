#include "common.h"
#include "field_stream.h"

void func_002045D0(s32 slot) {
    FieldStream *stream = &D_002395B4[slot];

    stream->unk8 = 0;
    stream->unkC = 0;
    stream->unk10 = 0;
    stream->command = 0;
    stream->done = 0;
    stream->buffer = NULL;
    ((s32 (*)(void *, s32, s32))*(s32 *)0x10199C)(stream->status, 0, sizeof(stream->status));
}
