#include "common.h"

typedef struct {
    s32 state;
    s32 flags;
    f32 time;
    void *data;
} Unk16E9D8;

typedef struct {
    s32 unk0;
    u8 pad4[0xC];
} Unk16EA98Entry;

typedef struct {
    Unk16EA98Entry first;
    Unk16EA98Entry e[6];
    Unk16EA98Entry last;
} Unk16EA98;

typedef struct {
    s32 unk0;
    s32 unk4;
} Unk16F098;

typedef struct {
    s32 unk0;
    u8 pad4[0x1C];
} Unk16F0F8;

extern Unk16E9D8 fxCastAuras[];
extern Unk16EA98 fxCastAuraRows[];
extern f32 fxStatusIconAlpha[];
extern Unk16F098 fxFailLabels[];
extern Unk16F0F8 fxStoredDamageMarks[];

void FxUnitInit(void) {
    s32 i;
    s32 j;
    Unk16EA98 *row;
    Unk16EA98Entry *entry;
    Unk16F098 *anim;
    Unk16F0F8 *slot;

    for (i = 0; i < 12; i++) {
        fxCastAuras[i].state = 0;
        fxCastAuras[i].data = NULL;
    }
    row = fxCastAuraRows;
    entry = row->e;
    for (j = 0; j < 12; j++, row++, entry += 8) {
        row->first.unk0 = 0;
        entry[0].unk0 = 0;
        entry[1].unk0 = 0;
        entry[2].unk0 = 0;
        entry[3].unk0 = 0;
        entry[4].unk0 = 0;
        entry[5].unk0 = 0;
        row->last.unk0 = 0;
    }
    for (i = 0; i < 12; i++) {
        fxStatusIconAlpha[i] = 1.0f;
    }
    anim = fxFailLabels;
    for (i = 0; i < 12; i++) {
        (anim++)->unk0 = -1;
    }
    slot = fxStoredDamageMarks;
    for (i = 0; i < 12; i++) {
        (slot++)->unk0 = 0;
    }
}
