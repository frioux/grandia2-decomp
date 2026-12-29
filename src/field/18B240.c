#include "common.h"
#include "field_debug.h"

typedef struct {
    s8 status;
    u8 pad1;
    u16 id; /* category << 13 | group << 8 | index */
    s16 count;
    u16 attr;
} OccsEntry;

extern char gDebugOccCursorMark[];
extern char gDebugOccGroupFormat[];
extern char gDebugOccNumberFormat[];
extern char gDebugOccKindFormat[];
extern char gDebugOccValueFormat[];
extern char gDebugOccFlag1SetText[];
extern char gDebugOccFlag1ClearText[];
extern char gDebugOccFlag2SetText[];
extern char gDebugOccFlag2ClearText[];
extern char gDebugOccFlagsFormat[];
extern char *gDebugOccKindNames[]; /* kind names */
extern s32 gDebugOccsCursor;     /* row */
extern s32 gDebugOccsIndex;     /* entry shown */
extern s32 gDebugOccsCursorColumn;     /* cursor line */
extern s32 gDebugOccsCursorLine;     /* and column */
extern void OccStopLoop(s16);
extern OccsEntry *OccsGet(s32);
extern s32 OccsGetCount(void);
extern void OccsWake(s16);
extern void OccsSleep(s16);

/* "OCCS": shows one occlusion entry and switches it */
void DebugOccsPage(void) {
    OccsEntry *entry;
    s32 count;

    count = OccsGetCount();
    if (count > 0) {
        if (gDebugOccsIndex >= count) {
            gDebugOccsIndex = count - 1;
        }
        entry = OccsGet(gDebugOccsIndex);
        if (gFieldPad->held & PAD_Y) {
            if ((gFieldPad->pressed & PAD_UP) && gDebugOccsCursor > 0) {
                gDebugOccsCursor -= 1;
                if (gDebugOccsCursor < 0) {
                    gDebugOccsCursor = 2;
                }
            } else if (gFieldPad->pressed & PAD_DOWN) {
                gDebugOccsCursor += 1;
                if (gDebugOccsCursor >= 3) {
                    gDebugOccsCursor = 0;
                }
            }
            if (gFieldPad->held & PAD_Y) {
                switch (gDebugOccsCursor) {
                case 0:
                    if (gFieldPad->pressed & PAD_LEFT) {
                        gDebugOccsIndex -= 1;
                        if (gDebugOccsIndex < 0) {
                            gDebugOccsIndex = 0;
                        }
                    }
                    if (gFieldPad->pressed & PAD_RIGHT) {
                        gDebugOccsIndex += 1;
                        if (gDebugOccsIndex >= count) {
                            gDebugOccsIndex = count - 1;
                        }
                    }
                    gDebugOccsCursorColumn = 1;
                    gDebugOccsCursorLine = 4;
                    break;
                case 1:
                    if (gFieldPad->held & (PAD_B | PAD_RIGHT)) {
                        OccsWake(gDebugOccsIndex);
                    } else if (gFieldPad->held & PAD_LEFT) {
                        OccsSleep(gDebugOccsIndex);
                    }
                    gDebugOccsCursorColumn = 1;
                    gDebugOccsCursorLine = 5;
                    break;
                case 2:
                    if (gFieldPad->held & PAD_B) {
                        OccStopLoop(gDebugOccsIndex);
                    }
                    gDebugOccsCursorColumn = 1;
                    gDebugOccsCursorLine = 6;
                    break;
                }
            }
        }
        njPrint(0xA0002, STR_0023EE58, count - 1);
        njPrintC((gDebugOccsCursorColumn << 16) | gDebugOccsCursorLine, gDebugOccCursorMark);
        njPrint(0x20004, STR_0023EE68, gDebugOccsIndex);
        njPrint(0x20003, STR_0023EE78, (entry->id >> 13) & 3);
        njPrint(0xE0003, gDebugOccGroupFormat, (entry->id >> 8) & 0x1F);
        njPrint(0x160003, gDebugOccNumberFormat, (u8)entry->id);
        if (entry->attr & 0x10) {
            njPrintC(0x20005, STR_0023EE88);
        } else {
            njPrintC(0x20005, STR_0023EE98);
        }
        if (entry->attr & 0x20) {
            njPrintC(0x20006, STR_0023EEB0);
        } else {
            njPrintC(0x20006, STR_0023EEC0);
        }
        njPrint(0x160004, gDebugOccKindFormat, gDebugOccKindNames[entry->status]);
        njPrint(0x160005, gDebugOccValueFormat, entry->count);
        if (entry->attr & 1) {
            njPrintC(0x160006, gDebugOccFlag1SetText);
        } else {
            njPrintC(0x160006, gDebugOccFlag1ClearText);
        }
        if (entry->attr & 2) {
            njPrintC(0x160007, gDebugOccFlag2SetText);
        } else {
            njPrintC(0x160007, gDebugOccFlag2ClearText);
        }
        njPrint(0x160008, gDebugOccFlagsFormat, (s16)entry->attr);
    }
}
