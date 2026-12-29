/* Parked: score 1667. Colour table set-up; the source of the loops and constants is laid out differently. */
#include "common.h"
#include "battle.h"

typedef struct {
    u32 colour;
    s32 value;
} Pair12F148;

typedef struct {
    u32 words[14];
    Pair12F148 pairs[24];
    u32 unkF8;
    u32 unkFC;
} Table16F328;

extern s32 D_16F278[];
extern s32 D_16F2B8[];
extern s32 D_16F2E8[];
extern u32 D_16F328[];

/* Clears the effect slots and builds their colour table. */
void FxTraceColoursInit(void) {
    s32 i;
    Pair12F148 first;

    for (i = 0; i < 16; i++) {
        D_16F278[i] = 0;
    }
    for (i = 0; i < 12; i++) {
        D_16F2B8[i] = 0;
    }
    for (i = 0; i < 16; i++) {
        D_16F2E8[i] = 0;
    }
    D_16F328[0] = 0xFFC0C0FF;
    D_16F328[1] = 0xC0;
    D_16F328[2] = 0xFFFFE614;
    D_16F328[3] = 0xFF0000;
    D_16F328[4] = 0xFF75E6BA;
    D_16F328[5] = 0x4A00;
    D_16F328[6] = 0xFFE0D49C;
    D_16F328[7] = 0x91826B;
    D_16F328[8] = 0xFFFFFF80;
    D_16F328[9] = 0xE6CF00;
    D_16F328[10] = 0xFF82FFFF;
    D_16F328[11] = 0x1917FF;
    D_16F328[12] = 0xFFFFBAFF;
    D_16F328[13] = 0x7547FF;
    for (i = 0; i < 0x18; i++) {
        ((Pair12F148 *)&D_16F328[14])[i] = *(Pair12F148 *)D_16F328;
    }
    D_16F328[0x3E] = 0xFFFF0000;
    D_16F328[0x3F] = 0;
}
