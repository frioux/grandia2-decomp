#include "common.h"
#include "field_stream.h"
#include "slots.h"

extern volatile s32 gMcMountArea;

void McDelete(void) {
    mcDeleteFile();
}

void McMount(s32 slot) {
    FieldStream *stream = &gMcWork[slot];

    if (stream->buffer == NULL) {
        s32 size = stream->bufferSize;

        if (size != 0) {
            s32 buffer = gMcMountArea;

            stream->buffer = (void *)buffer;
            (*(s32 (**)(s32, s32, s32, s32))memsetSlot)(buffer, 0, size, buffer);
            (*(s32 (**)(s32, void *, s32))mcMountSlot)(slot, stream->buffer, stream->bufferSize);
        } else {
            stream->buffer = NULL;
        }
    }
}
