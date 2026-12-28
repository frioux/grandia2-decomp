#include "common.h"
#include "field_occ.h"

void OccWake(s16 index) {
    OccEntry *o;

    if (index >= 0 && index < D_00238F68->count) {
        o = (OccEntry *)(index * sizeof(OccEntry) + (u32)D_00238F68->items); /* matching quirk */
        if (o->state == 0) {
            o->state = 1;
            o->flags |= 0x10;
        }
    }
}

void OccStopLoop(s16 index) {
    OccEntry *o;
    u16 flags;

    if (index >= 0 && index < D_00238F68->count) {
        o = (OccEntry *)(index * sizeof(OccEntry) + (u32)D_00238F68->items); /* matching quirk */
        flags = o->flags;
        if (flags & 0x10) {
            o->flags = flags | 0x20;
        }
    }
}

void OccSleep(s16 index) {
    OccEntry *o;
    u16 flags;

    if (index >= 0 && index < D_00238F68->count) {
        o = (OccEntry *)(index * sizeof(OccEntry) + (u32)D_00238F68->items); /* matching quirk */
        flags = o->flags;
        if (flags & 0x10) {
            o->state = 0;
            o->flags = flags & 0xFFEF;
        }
    }
}

s32 OccIsSleeping(s16 index) {
    if (index < D_00238F68->count) {
        return D_00238F68->items[index].state == 0;
    }
    return -1;
}
