#include "common.h"
#include "field_stream.h"
#include "slots.h"

extern volatile s32 D_0023A3B0;

void func_00204490(void) {
    mcDeleteFile();
}

void func_002044B8(s32 slot) {
    FieldStream *stream = &gMcWork[slot];

    if (stream->buffer == NULL) {
        s32 size = stream->bufferSize;

        if (size != 0) {
            s32 buffer = D_0023A3B0;

            stream->buffer = (void *)buffer;
            (*(s32 (**)(s32, s32, s32, s32))memsetSlot)(buffer, 0, size, buffer);
            (*(s32 (**)(s32, void *, s32))mcMountSlot)(slot, stream->buffer, stream->bufferSize);
        } else {
            stream->buffer = NULL;
        }
    }
}
