#include "common.h"
#include "battle.h"
#include "btl_actor.h"

typedef struct {
    u32 colour;
    u32 value;
} Pair12F148;

extern s32 fxTraceStrips[];
extern s32 fxUnitTraces[];
extern s32 pointTrails[];
typedef struct {
    Pair12F148 ramp[7];
    Pair12F148 slot[57];
} TrailColours;
extern TrailColours fxTraceColors;

/* Clears the effect slots and builds their colour table. */
void FxTraceColoursInit(void) {
    s32 i;
    s32 j;

    {
        s32 *p;

        for (i = 0, p = fxTraceStrips; i < 16; i++) {
            *p++ = 0;
        }
        for (i = 0, p = fxUnitTraces; i < 12; i++) {
            *p++ = 0;
        }
        for (i = 0, p = pointTrails; i < 16; i++) {
            *p++ = 0;
        }
    }
    fxTraceColors.ramp[0].colour = 0xFFC0C0FF;
    fxTraceColors.ramp[0].value = 0xC0;
    fxTraceColors.ramp[1].colour = 0xFFFFE614;
    fxTraceColors.ramp[1].value = 0xFF0000;
    fxTraceColors.ramp[2].colour = 0xFF75E6BA;
    fxTraceColors.ramp[2].value = 0x4A00;
    fxTraceColors.ramp[3].colour = 0xFFE0D49C;
    fxTraceColors.ramp[3].value = 0x91826B;
    fxTraceColors.ramp[4].colour = 0xFFFFFF80;
    fxTraceColors.ramp[4].value = 0xE6CF00;
    fxTraceColors.ramp[5].colour = 0xFF82FFFF;
    fxTraceColors.ramp[5].value = 0x1917FF;
    fxTraceColors.ramp[6].colour = 0xFFFFBAFF;
    fxTraceColors.ramp[6].value = 0x7547FF;
    {
        Pair12F148 *out = fxTraceColors.slot;

        for (j = 0; j < 57; j++) {
            out[j].colour = fxTraceColors.ramp[0].colour;
            out[j].value = fxTraceColors.ramp[0].value;
        }
    }
    fxTraceColors.slot[24].colour = 0xFFFF0000;
    fxTraceColors.slot[24].value = 0;
}
