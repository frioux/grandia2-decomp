#include "common.h"
#include "field_debug.h"
#include "slots.h"

extern s32 gDebugNindowsCursor;
extern s8 gDebugNindowsSwitch;

void DebugNindowsPage(void) {
    DebugPuts(0xA0002, STR_0023CE70);
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugNindowsCursor -= 1;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugNindowsCursor += 1;
        }
        if (gDebugNindowsCursor >= 2) {
            gDebugNindowsCursor = 0;
        }
        if (gDebugNindowsCursor < 0) {
            gDebugNindowsCursor = 1;
        }
        if (gDebugNindowsCursor == 0 && (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT))) {
            if (gDebugNindowsSwitch == 1) {
                gDebugNindowsSwitch = 0;
            } else {
                gDebugNindowsSwitch = 1;
            }
        }
    }
    DebugPuts((gDebugNindowsCursor + 5) | 0x10000, STR_0023CE78);
    DebugPuts(0x20005, STR_0023CE80);
    if (gDebugNindowsSwitch == 1) {
        DebugPuts(0xA0005, STR_0023CE88);
    } else {
        DebugPuts(0xA0005, STR_0023CE90);
    }
}

typedef struct {
    u8 pad0[0x34];
    u32 vuTicks;
    u32 gsTicks;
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
    gs = ((f32) syTmrCountToMicro(gPerfStats.gsTicks)) / 333.33f;
    gs += ((f32) syTmrCountToMicro((&gPerfStats)->vuTicks)) / 333.33f;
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
    njPrint((x << 16) | (y + 3), STR_0023CEE0, gs);
    njPrintColor(0xFFB0B0B0);
}
