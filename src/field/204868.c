#include "common.h"
#include "field_stream.h"
#include "slots.h"

extern void McWorkReset();

s32 McEventCallback(s32 slot, s32 command, s32 value) {
    FieldStream *stream = &gMcWork[slot];

    switch (command) {
    case 18:
        stream->open = 1;
        stream->bufferSize = (value << 9) + 0x20;
        stream->sectors = value;
        break;
    case 1:
        if (value == 0) {
            stream->command = command;
            if (mcGetDiskInfo(slot, stream->status) == 0) {
                stream->done = command;
            }
            stream->value = 0;
        }
        break;
    case 2:
        if (stream->buffer != NULL) {
            stream->buffer = NULL;
        }
        McWorkReset(slot);
        stream->open = 0;
        break;
    default:
        mcGetDiskInfo(slot, stream->status);
        stream->value = value;
        break;
    }
    stream->unk10 = 0;
    return 0;
}
