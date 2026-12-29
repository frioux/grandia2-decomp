#include "common.h"
#include "field_occ.h"

void OccWake(s16 index) {
    if (index >= 0 && index < occTable->count) {
        if (occTable->items[index].state == 0) {
            occTable->items[index].state = 1;
            occTable->items[index].flags |= 0x10;
        }
    }
}

void OccStopLoop(s16 index) {
    u16 flags;

    if (index >= 0 && index < occTable->count) {
        flags = occTable->items[index].flags;
        if (flags & 0x10) {
            occTable->items[index].flags = flags | 0x20;
        }
    }
}

void OccSleep(s16 index) {
    u16 flags;

    if (index >= 0 && index < occTable->count) {
        flags = occTable->items[index].flags;
        if (flags & 0x10) {
            occTable->items[index].state = 0;
            occTable->items[index].flags = flags & 0xFFEF;
        }
    }
}

s32 OccIsSleeping(s16 index) {
    if (index < occTable->count) {
        return occTable->items[index].state == 0;
    }
    return -1;
}
