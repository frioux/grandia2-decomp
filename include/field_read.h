#ifndef FIELD_READ_H
#define FIELD_READ_H

#include "common.h"

/* The field's queue of archive reads: one slot per request, processed one at
   a time. */

/* what afsGetState answers */
enum {
    AFS_STOPPED = 1,
    AFS_READING,
    AFS_DONE,
    AFS_ERROR
};

/* FieldReadSlot.state */
enum {
    FIELD_READ_WAITING,
    FIELD_READ_READING,
    FIELD_READ_DONE
};

#define SECTOR_SHIFT 11

typedef struct {
    u8 id;
    u8 used;
    u8 pad2;
    u8 state; /* FIELD_READ_* */
    void *handle; /* the open file */
    u8 partition;
    u8 file;
    u8 padA[2];
    void *buffer;
    s32 unk10;
    s32 sectors;
    void *(*alloc)(s32 size); /* gets the buffer when the size is known */
    u8 pad1C[4];
} FieldReadSlot; /* size 0x20 */

#define FIELD_READ_SLOTS 16

typedef struct {
    s32 count;
    FieldReadSlot slots[32]; /* there is only room for FIELD_READ_SLOTS */
} FieldReadTable;

extern FieldReadTable *gFieldReadTable;

/* the requests waiting to be read */
typedef struct {
    u8 count;
    FieldReadSlot *items[1];
} FieldReadQueue;

extern FieldReadQueue gFieldReadQueue;

/* reading at once, over again until it works */
extern s32 FieldAfsLoadPartitionRetry(s32 partition, char *name, s32 *table, s32 count);
extern void *FieldAfsOpenRetry(s32 partition, s32 file);
extern void FieldAfsReadStart(void *file, s32 sectors, void *buffer);
extern s32 FieldAfsGetState(void *file);
extern s32 FieldGdFsOpen(char *name, s32 dir);
extern s32 FieldGdFsRead(s32 file, s32 sectors, void *buffer);

/* asks for a file of an archive; `alloc` gets its buffer when it is about to be
 * read. The number it returns stands for the request in the others. */
extern u8 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32 size));
extern s32 FieldReadState(s32 id);
extern void *FieldReadData(s32 id);
extern s32 FieldReadSectors(s32 id);
extern s32 FieldReadFree(s32 id); /* returns nothing, for all its type */

extern FieldReadSlot *FieldReadSlotNew(void);
extern FieldReadSlot *FieldReadSlotFind(s32 id);
extern void FieldReadQueuePush(FieldReadSlot *slot);
extern FieldReadSlot **FieldReadQueuePop(void);

#endif
