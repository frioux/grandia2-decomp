#include "common.h"
#include "field_debug.h"
#include "slots.h"

extern s32 gDebugNindowsCursor;
extern s8 gDebugNindowsSwitch;

void DebugNindowsPage(void) {
    s32 (*temp_a2)();
    s32 temp_a0;
    s32 var_v1;
    (*((s32 (**)()) njPrintCSlot))(0xA0002, STR_0023CE70, temp_a2);
    if ((*((s32 *) (((u8 *) gFieldPad) + 8))) & 0x200) {
        if ((*((s32 *) (((u8 *) gFieldPad) + 0x10))) & 0x10) {
            gDebugNindowsCursor -= 1;
        }
        temp_a0 = *((s32 *) (((u8 *) gFieldPad) + 0x10));
        if (temp_a0 & 0x20) {
            gDebugNindowsCursor += 1;
        }
        var_v1 = gDebugNindowsCursor;
        if (var_v1 >= 2) {
            gDebugNindowsCursor = 0;
            var_v1 = 0;
        }
        if (var_v1 < 0) {
            gDebugNindowsCursor = 1;
            var_v1 = 1;
        }
        if ((var_v1 == 0) && (temp_a0 & 0xC0)) {
            if (gDebugNindowsSwitch == 1) {
                gDebugNindowsSwitch = 0;
            } else {
                gDebugNindowsSwitch = 1;
            }
        }
    }
    (*((s32 (**)()) njPrintCSlot))((gDebugNindowsCursor + 5) | 0x10000, STR_0023CE78);
    temp_a2 = *((s32 *) 0x100818);
    temp_a2(0x20005, STR_0023CE80);
    if (gDebugNindowsSwitch == 1) {
        (*((s32 (**)()) njPrintCSlot))(0xA0005, STR_0023CE88);
        return;
    }
    (*((s32 (**)()) njPrintCSlot))(0xA0005, STR_0023CE90);
}

typedef struct {
    u8 pad0[0x34];
    u32 unk34;
    u32 unk38;
} DmaTimes;

extern s32 gPerfCorner;   /* corner of the screen */
extern u32 gPerfColors[]; /* colors, good to bad */
extern u32 gPerfFrameTicks;
extern u32 gFieldDrawTime;
extern u32 gFieldUpdateTime;
extern DmaTimes gPerfStats;
extern s32 DebugGetMode(void);

/* prints the frame times in milliseconds, colored by how bad they are */
void DebugPerfPrint(void) {
    f32 frame;
    f32 cpu;
    f32 vu;
    f32 gs;
    f32 *last;
    s32 color;
    s32 x;
    s16 y;
    frame = (((f32) syTmrCountToMicro(gPerfFrameTicks)) / 333.33f) + 4.0f;
    cpu = ((f32) syTmrCountToMicro(gFieldUpdateTime)) / 333.33f;
    vu = ((f32) syTmrCountToMicro(gFieldDrawTime)) / 333.33f;
    sysPerfStatsGet(&gPerfStats);
    gs = ((f32) syTmrCountToMicro(gPerfStats.unk38)) / 333.33f;
    gs += ((f32)
syTmrCountToMicro((&gPerfStats)->unk34)
) / 333.33f;
    if (DebugGetMode() == 1) {
        x = 0x1B;
        y = 0x1C;
    } else {
        x = ((gPerfCorner % 3) * 13) + 1;
        y = ((gPerfCorner / 3) * 12) + 4;
    }
    njPrint((x << 16) | y, STR_0023CE98, frame);
    do { /* matching quirk */
        if (cpu > 40.0f) {
            color = 0;
        } else
            if (cpu <= 20.0f) {
            color = 3;
        } else
            if (cpu <= 30.0f) {
            color = 2;
        } else
            if (cpu <= 40.0f) {
            color = 1;
        }
    }
    while (0);
    njPrintColor(gPerfColors[color]);
    njPrint((x << 16) | (y + 1), STR_0023CEB0, cpu);
    do { /* matching quirk */
        if (vu > 70.0f) {
            color = 0;
        } else
            if (vu <= 40.0f) {
            color = 3;
        } else
            if (vu <= 55.0f) {
            color = 2;
        } else
            if (vu <= 70.0f) {
            color = 1;
        }
    }
    while (0);
    njPrintColor(gPerfColors[color]);
    njPrint((x << 16) | (y + 2), STR_0023CEC8, vu);
    do { /* matching quirk */
        if (gs > 90.0f) {
            color = 0;
        } else
            if (gs <= 40.0f) {
            color = 3;
        } else
            if (gs <= 60.0f) {
            color = 2;
        } else
            if (gs <= 90.0f) {
            color = 1;
        }
    }
    while (0);
    last = &gs;
    njPrintColor(gPerfColors[color]);
    njPrint((x << 16) | (y + 3), STR_0023CEE0,
            gs);
    njPrintColor(0xFFB0B0B0);
}
