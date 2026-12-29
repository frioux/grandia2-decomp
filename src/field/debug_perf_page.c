/*
 * The debug performance page.
 */
#pragma cc 991111-01

#include "common.h"
#include "field_debug.h"
#include "slots.h"

#define POLYGON_LISTS 5 /* opaque, opaque modifier, translucent, translucent modifier, punch-through */
#define sysGetPerfStats (*(void (**)(PerfStats *))sysPerfStatsGetSlot)
#define gsTextureMemory (*(u32 (**)(s32))njCalcTextureSlot) /* 0: free, 1: largest free block, 2: all */
#define PERF_LINES 4
#define PERF_CORNERS 9

typedef struct {
    s32 nativeSize;
    s32 nativeUsed;
    s32 nativePeak;
    s32 listSize[POLYGON_LISTS];
    s32 listUsed[POLYGON_LISTS];
    s32 taTime; /* ms */
    s32 renderTime;
} PerfStats;

extern PerfStats gPerfStats;
extern s32 gPerfCorner;
extern s8 gPerfShow;
extern s8 gFixed30Fps;
extern s32 gLibVersion;
extern s32 gDrawVertices;
extern s32 gDrawPolygons;
extern s32 gDrawObjects;
extern s32 gDrawParts;
extern s32 sPerfCursor;
extern s32 sPerfCursorLine;
extern char *gDebugOffOn[];
extern char *gDebugCornerNames[];

char *FieldMapVersionString(void);
void ProfileSetOn(s32 on);
s32 ProfileIsOn(void);

/* The PERFORMANCE page: versions, switches, what was drawn and memory use. */
void DebugPerformancePage(void) {
    s32 memTotal;
    s32 memBlock;
    u32 texFree;
    u32 texTotal;
    u32 texBlock;
    u32 pressed;
    s32 on;

    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            sPerfCursor--;
        }
        pressed = gFieldPad->pressed;
        if (pressed & PAD_DOWN) {
            sPerfCursor++;
        }
        if (sPerfCursor >= PERF_LINES) {
            sPerfCursor = 0;
        }
        if (sPerfCursor < 0) {
            sPerfCursor = PERF_LINES - 1;
        }
        switch (sPerfCursor) {
        case 0:
            sPerfCursorLine = 0;
            if (pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (gPerfShow == 1) {
                    gPerfShow = 0;
                } else {
                    gPerfShow = 1;
                }
            }
            break;
        case 1:
            sPerfCursorLine = 1;
            if (pressed & PAD_LEFT) {
                gPerfCorner--;
            }
            if (pressed & PAD_RIGHT) {
                gPerfCorner++;
            }
            if (gPerfCorner >= PERF_CORNERS) {
                gPerfCorner = 0;
            }
            if (gPerfCorner < 0) {
                gPerfCorner = PERF_CORNERS - 1;
            }
            break;
        case 2:
            sPerfCursorLine = 2;
            if (pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (gFixed30Fps == 1) {
                    gFixed30Fps = 0;
                } else {
                    gFixed30Fps = 1;
                }
            }
            break;
        case 3:
            sPerfCursorLine = 3;
            if (pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (ProfileIsOn() != 0) {
                    ProfileSetOn(0);
                } else {
                    ProfileSetOn(1);
                }
            }
            break;
        default:
            sPerfCursorLine = 0;
            break;
        }
    }
    sysGetPerfStats(&gPerfStats);
    DebugPrintf(0xA0002, STR_0023C480);
    DebugPrintf(0x1A0003, STR_0023C490, STR_0023C4A0);
    DebugPrintf(0x1A0004, STR_0023C4A8, gLibVersion);
    DebugPrintf(0x1A0005, STR_0023C4B8, STR_0023C4C8);
    DebugPrintf(0x1A0006, STR_0023C4D8, STR_0023C4E8);
    DebugPrintf(0x1A0007, STR_0023C4F8, FieldMapVersionString());
    DebugPuts((sPerfCursorLine + 4) | 0x10000, STR_0023C508);
    on = gPerfShow & 1;
    DebugPrintf(0x20004, STR_0023C510, gDebugOffOn[on]);
    DebugPuts(0x20005, STR_0023C520);
    DebugPuts(0xA0005, gDebugCornerNames[gPerfCorner]);
    on = gFixed30Fps & 1;
    DebugPrintf(0x20006, STR_0023C530, gDebugOffOn[on]);
    on = ProfileIsOn() & 1;
    DebugPrintf(0x20007, STR_0023C548, gDebugOffOn[on]);
    DebugPrintf(0x20008, STR_0023C560);
    DebugPrintf(0x20009, STR_0023C570, gDrawObjects);
    DebugPrintf(0x2000A, STR_0023C580, gDrawParts);
    DebugPrintf(0x2000B, STR_0023C590, gDrawVertices);
    DebugPrintf(0x2000C, STR_0023C5A8, gDrawPolygons);
    gDrawVertices = 0;
    gDrawPolygons = 0;
    gDrawParts = 0;
    gDrawObjects = 0;
    syMallocStat(&memTotal, &memBlock);
    DebugPuts(0x180009, STR_0023C5C0);
    DebugPrintf(0x18000A, STR_0023C5D0, memTotal);
    DebugPrintf(0x18000B, STR_0023C5E0, memBlock);
    texFree = gsTextureMemory(0);
    texTotal = gsTextureMemory(2);
    texBlock = gsTextureMemory(1);
    DebugPuts(0x18000D, STR_0023C5F0);
    DebugPrintf(0x18000E, STR_0023C600, texFree, texTotal);
    DebugPrintf(0x18000F, STR_0023C618, texBlock);
    DebugPrintf(0x180010, STR_0023C630, (f32)texFree / (f32)texTotal * 100.0f);
    DebugPuts(0x180011, STR_0023C640);
    DebugPrintf(0x180012, STR_0023C648, gPerfStats.taTime);
    DebugPrintf(0x180013, STR_0023C658, gPerfStats.renderTime);
    DebugPuts(0x2000D, STR_0023C668);
    DebugPrintf(0x2000E, STR_0023C678, gPerfStats.nativeUsed, gPerfStats.nativeSize);
    DebugPrintf(0x2000F, STR_0023C690, gPerfStats.nativePeak);
    DebugPuts(0x20011, STR_0023C6A0);
    DebugPrintf(0x20012, STR_0023C6B8, gPerfStats.listUsed[0], gPerfStats.listSize[0]);
    DebugPrintf(0x20013, STR_0023C6C8, gPerfStats.listUsed[1], gPerfStats.listSize[1]);
    DebugPrintf(0x20014, STR_0023C6D8, gPerfStats.listUsed[2], gPerfStats.listSize[2]);
    DebugPrintf(0x20015, STR_0023C6E8, gPerfStats.listUsed[3], gPerfStats.listSize[3]);
    DebugPrintf(0x20016, STR_0023C6F8, gPerfStats.listUsed[4], gPerfStats.listSize[4]);
}
