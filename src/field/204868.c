#include "common.h"
#include "field_stream.h"

extern void func_002045D0();

s32 func_00204868(s32 slot, s32 command, s32 value) {
    FieldStream *stream = &D_002395B4[slot];

    switch (command) {
    case 18:
        stream->open = 1;
        stream->bufferSize = (value << 9) + 0x20;
        stream->sectors = value;
        break;
    case 1:
        if (value == 0) {
            stream->command = command;
            if ((*(s32 (**)())0x10023C)(slot, stream->status) == 0) {
                stream->done = command;
            }
            stream->value = 0;
        }
        break;
    case 2:
        if (stream->buffer != NULL) {
            stream->buffer = NULL;
        }
        func_002045D0(slot);
        stream->open = 0;
        break;
    default:
        (*(s32 (**)())0x10023C)(slot, stream->status);
        stream->value = value;
        break;
    }
    stream->unk10 = 0;
    return 0;
}
