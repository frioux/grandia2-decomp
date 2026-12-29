/* The field's two stream slots, over the main executable's calls at
 * 0x100234 to 0x1002A4. The member names are inferred. */
#ifndef FIELD_STREAM_H
#define FIELD_STREAM_H

#include "common.h"

/* what the card library's callbacks are told about (include/mc.h) */
#define MC_DONE_MOUNT 1
#define MC_DONE_REMOVED 2
#define MC_DONE_FORMAT 3
#define MC_DONE_READ 0xB
#define MC_DONE_SAVE 0xC

typedef struct FieldStream {
    s16 command;
    s16 done;
    s32 value;
    s32 progress;       /* bytes moved, */
    s32 total;          /* of these */
    s32 working;        /* what the progress is of (MC_DONE_*); 0 when done */
    u8 status[0x38];    /* mcGetDiskInfo's CardDiskInfo */
    s32 open;
    void *buffer;
    s32 bufferSize;
    s32 sectors;
} FieldStream;

extern FieldStream *gMcWork;

#endif
