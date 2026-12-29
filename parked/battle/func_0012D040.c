/* Parked: score 430 (levers). */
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
    Unk16EA98Entry e[8];
} Unk16EA98;

typedef struct {
    s32 unk0;
    s32 unk4;
} Unk16F098;

typedef struct {
    s32 unk0;
    u8 pad4[0x1C];
} Unk16F0F8;

extern Unk16E9D8 D_0016E9D8[];
extern Unk16EA98 D_0016EA98[];
extern f32 D_00165D70[];
extern Unk16F098 D_0016F098[];
extern Unk16F0F8 D_0016F0F8[];

void UnitEffectsReset(void) {
    s32 i;
    for (i = 0; i < 12; i++) {
        D_0016E9D8[i].state = 0;
        D_0016E9D8[i].data = (void *) 0;
    }
    for (i = 0; i < 12; i++) {
        D_0016EA98[i].e[0].unk0 = 0;
        D_0016EA98[i].e[5].unk0 = 0;
        D_0016EA98[i].e[1].unk0 = 0;
        D_0016EA98[i].e[2].unk0 = 0;
        D_0016EA98[i].e[3].unk0 = 0;
        D_0016EA98[i].e[4].unk0 = 0;
        D_0016EA98[i].e[6].unk0 = 0;
        do {
            D_0016EA98[i].e[7].unk0 = 0;
        }
        while (0);
    }
    for (i = 0; i < 12; i++) {
        D_00165D70[i] = 1.0f;
    }
    for (i = 0; i < 12; i++) {
        D_0016F098[i].unk0 = -1;
    }
    for (i = 0; i < 12; i++) {
        D_0016F0F8[i].unk0 = 0;
    }
}
