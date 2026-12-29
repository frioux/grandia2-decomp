#ifndef FIELD_READ_H
#define FIELD_READ_H

#include "common.h"

/* The field's queue of archive reads: one slot per request, processed one at
   a time. */

typedef struct {
    u8 id;
    u8 used;
    u8 pad2;
    u8 state; /* 2: the data has arrived */
    u8 pad4[4];
    u8 partition;
    u8 file;
    u8 padA[2];
    void *buffer;
    s32 unk10;
    s32 sectors;
    void *(*alloc)(s32 size); /* gets the buffer when the size is known */
    u8 pad1C[4];
} FieldReadSlot; /* size 0x20 */

typedef struct {
    s32 unk0;
    FieldReadSlot slots[32];
} FieldReadTable;

extern FieldReadTable *gFieldReadTable;

/* the requests waiting to be read */
typedef struct {
    u8 count;
    FieldReadSlot *items[1];
} FieldReadQueue;

extern FieldReadQueue gFieldReadQueue;

extern FieldReadSlot *FieldReadSlotNew(void);
extern FieldReadSlot *FieldReadSlotFind(s32 id);
extern void FieldReadQueuePush(FieldReadSlot *slot);
extern FieldReadSlot **FieldReadQueuePop(void);

#endif
