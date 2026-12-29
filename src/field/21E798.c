#include "common.h"

typedef struct {
    s32 count;
    u8 entries[20][0x4C];
} S23B140;

extern S23B140 *gPartTexTable;
extern void PartTexInit(S23B140 *);

void *PartTexAlloc(u32 memory) {
    u32 p = memory;
    S23B140 *t;

    p = (p & 0x1F) ? (p & ~0x1F) + 0x20 : p;
    t = (S23B140 *) p;
    gPartTexTable = t;
    p += sizeof(S23B140);
    t->count = 20;
    PartTexInit(t);
    return (void *) p;
}
