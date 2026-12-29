#include "common.h"
#include "field_save.h"


/* adds to and takes from the party's gold */
void SaveWordAdd(s32 amount) {
    gSaveData->gold += amount;
}

void SaveWordSub(s32 amount) {
    gSaveData->gold -= amount;
}

/* Reads a little-endian operand of a script or text code. */
u8 *EvtScnrReadU16(u8 *p, u16 *value) {
    *value = *p++;
    *value += *p++ << 8;
    return p;
}

u8 *EvtScnrReadU32(u8 *p, u32 *value) {
    *value = *p++;
    *value |= *p++ << 8;
    *value |= *p++ << 16;
    *value |= *p++ << 24;
    return p;
}
