#include "common.h"
#include "field_stream.h"
#include "slots.h"

s32 McWorkReset(s32 slot);

s32 EvtScnrInputUpdate(s32 slot) {
    FieldStream *stream = &gMcWork[slot];

    if (stream->buffer != NULL && mcStat(slot) == 0) {
        mcUnmount(slot);
        stream->buffer = NULL;
        return McWorkReset(slot);
    }
}
