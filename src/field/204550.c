#include "common.h"
#include "field_stream.h"

s32 func_002045D0(s32 slot);

s32 func_00204550(s32 slot) {
    FieldStream *stream = &D_002395B4[slot];

    if (stream->buffer != NULL && (*(s32 (**)(s32))0x1002A0)(slot) == 0) {
        (*(s32 (**)(s32))0x1002A4)(slot);
        stream->buffer = NULL;
        return func_002045D0(slot);
    }
}
