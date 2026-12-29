#include "common.h"

/* the start of the saved game state */
typedef struct {
    u8 pad0[4];
    s32 word;
} SavedState;

extern SavedState *gSaveData;

void SaveWordAdd(s32 amount) {
    gSaveData->word += amount;
}

void SaveWordSub(s32 amount) {
    gSaveData->word -= amount;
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
