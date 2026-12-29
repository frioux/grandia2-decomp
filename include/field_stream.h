/* The field's two stream slots, over the main executable's calls at
 * 0x100234 to 0x1002A4. The member names are inferred. */
#ifndef FIELD_STREAM_H
#define FIELD_STREAM_H

#include "common.h"

typedef struct FieldStream {
    s16 command;
    s16 done;
    s32 value;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 status[0x38];
    s32 open;
    void *buffer;
    s32 bufferSize;
    s32 sectors;
} FieldStream;

extern FieldStream *D_002395B4;

#endif
