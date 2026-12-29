#include "common.h"

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 pad4[0x38];
    s32 unk3C;
    u8 pad40[8];
} S21A508;

typedef struct {
    s32 count;
    u8 pad4[4];
    S21A508 entries[1];
} S24945C;

extern S24945C *gFldPointLights;

S21A508 *FldPointLightAdd(s16 arg0) {
    S24945C *t = gFldPointLights;
    s32 n = t->count++;
    S21A508 *e = &t->entries[n];

    e->unk0 = arg0;
    e->unk3 = 0;
    e->unk3C = 0;
    return e;
}
