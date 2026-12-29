#pragma oldas
#include "common.h"
#include "slots.h"
extern s32 gDebugShowAxes;
extern s8 gPerfShow;
extern s8 gDebugPrintSize;
extern void DebugPerfPrint(void);
extern void DbgDrawAxes(double);

void DebugOverlayDraw(void) {
    if (gDebugShowAxes != 0) {
        DbgDrawAxes(100.0);
    }
    njPrintSize(gDebugPrintSize);
    if (gPerfShow == 1) {
        DebugPerfPrint();
    }
}
