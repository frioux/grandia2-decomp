#include "common.h"
#include "battle.h"

typedef struct {
    u32 colour;
    u32 value;
} Pair12F148;

extern s32 D_16F278[];
extern s32 D_16F2B8[];
extern s32 D_16F2E8[];
typedef struct {
    Pair12F148 ramp[7];
    Pair12F148 slot[57];
} TrailColours;
extern TrailColours D_16F328;

/* Clears the effect slots and builds their colour table. */
void FxTraceColoursInit(void) {
    s32 i;
    s32 j;

    {
        s32 *p;

        for (i = 0, p = D_16F278; i < 16; i++) {
            *p++ = 0;
        }
        for (i = 0, p = D_16F2B8; i < 12; i++) {
            *p++ = 0;
        }
        for (i = 0, p = D_16F2E8; i < 16; i++) {
            *p++ = 0;
        }
    }
    D_16F328.ramp[0].colour = 0xFFC0C0FF;
    D_16F328.ramp[0].value = 0xC0;
    D_16F328.ramp[1].colour = 0xFFFFE614;
    D_16F328.ramp[1].value = 0xFF0000;
    D_16F328.ramp[2].colour = 0xFF75E6BA;
    D_16F328.ramp[2].value = 0x4A00;
    D_16F328.ramp[3].colour = 0xFFE0D49C;
    D_16F328.ramp[3].value = 0x91826B;
    D_16F328.ramp[4].colour = 0xFFFFFF80;
    D_16F328.ramp[4].value = 0xE6CF00;
    D_16F328.ramp[5].colour = 0xFF82FFFF;
    D_16F328.ramp[5].value = 0x1917FF;
    D_16F328.ramp[6].colour = 0xFFFFBAFF;
    D_16F328.ramp[6].value = 0x7547FF;
    {
        Pair12F148 *out = D_16F328.slot;

        for (j = 0; j < 57; j++) {
            out[j].colour = D_16F328.ramp[0].colour;
            out[j].value = D_16F328.ramp[0].value;
        }
    }
    D_16F328.slot[24].colour = 0xFFFF0000;
    D_16F328.slot[24].value = 0;
}
