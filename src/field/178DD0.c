#include "common.h"
#include "field_debug.h"

extern s32 gDebugMode;
extern s32 gDebugTopCursor;
extern char gDebugCursorMark[]; /* the cursor mark */
extern s32 gDebugMenu1Cursor;
extern s32 gDebugMenu2Cursor;

s32 DebugGetMode(void) {
    return gDebugMode;
}

/* the top menu: the debug sub menus and tools */
s32 DebugTopMenu(void) {
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugTopCursor -= 1;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugTopCursor += 1;
        }
        if (gDebugTopCursor >= 7) {
            gDebugTopCursor = 0;
        }
        if (gDebugTopCursor < 0) {
            gDebugTopCursor = 6;
        }
    }
    njPrintC((gDebugTopCursor + 4) | 0x20000, gDebugCursorMark);
    njPrintC(0x20002, STR_0023BE68);
    njPrintC(0x30004, STR_0023BE78);
    njPrintC(0x30005, STR_0023BE88);
    njPrintC(0x30006, STR_0023BE98);
    njPrintC(0x30007, STR_0023BEA8);
    njPrintC(0x30008, STR_0023BEB8);
    njPrintC(0x30009, STR_0023BEC8);
    njPrintC(0x3000A, STR_0023BED0);
    return gDebugTopCursor + 1;
}

/* "DEBUG SUB MENU 1": camera, light, performance, program call, map jump, ... */
s32 DebugMenu1(void) {
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugMenu1Cursor -= 1;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugMenu1Cursor += 1;
        }
        if (gDebugMenu1Cursor >= 16) {
            gDebugMenu1Cursor = 0;
        }
        if (gDebugMenu1Cursor < 0) {
            gDebugMenu1Cursor = 15;
        }
    }
    njPrintC((gDebugMenu1Cursor + 4) | 0x20000, gDebugCursorMark);
    njPrintC(0x20002, STR_0023BEE0);
    njPrintC(0x30004, STR_0023BEF8);
    njPrintC(0x30005, STR_0023BF00);
    njPrintC(0x30006, STR_0023BF08);
    njPrintC(0x30007, STR_0023BF18);
    njPrintC(0x30008, STR_0023BF28);
    njPrintC(0x30009, STR_0023BF38);
    njPrintC(0x3000A, STR_0023BF40);
    njPrintC(0x3000B, STR_0023BF48);
    njPrintC(0x3000C, STR_0023BF50);
    njPrintC(0x3000D, STR_0023BF58);
    njPrintC(0x3000E, STR_0023BF60);
    njPrintC(0x3000F, STR_0023BF68);
    njPrintC(0x30010, STR_0023BF78);
    njPrintC(0x30011, STR_0023BF80);
    njPrintC(0x30012, STR_0023BF90);
    njPrintC(0x30013, STR_0023BF98);
    return gDebugMenu1Cursor + 1;
}

/* "DEBUG SUB MENU 2": sound, memory, display mode, file mode, ... */
s32 DebugMenu2(void) {
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugMenu2Cursor -= 1;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugMenu2Cursor += 1;
        }
        if (gDebugMenu2Cursor >= 18) {
            gDebugMenu2Cursor = 0;
        }
        if (gDebugMenu2Cursor < 0) {
            gDebugMenu2Cursor = 17;
        }
    }
    njPrintC((gDebugMenu2Cursor + 4) | 0x20000, gDebugCursorMark);
    njPrintC(0x20002, STR_0023BFA0);
    njPrintC(0x30004, STR_0023BFB8);
    njPrintC(0x30005, STR_0023BFC0);
    njPrintC(0x30006, STR_0023BFC8);
    njPrintC(0x30007, STR_0023BFD8);
    njPrintC(0x30008, STR_0023BFE8);
    njPrintC(0x30009, STR_0023BFF0);
    njPrintC(0x3000A, STR_0023C000);
    njPrintC(0x3000B, STR_0023C010);
    njPrintC(0x3000C, STR_0023C018);
    njPrintC(0x3000D, STR_0023C020);
    njPrintC(0x3000E, STR_0023C028);
    njPrintC(0x3000F, STR_0023C038);
    njPrintC(0x30010, STR_0023C048);
    njPrintC(0x30011, STR_0023C050);
    njPrintC(0x30012, STR_0023C060);
    njPrintC(0x30013, STR_0023C068);
    njPrintC(0x30014, STR_0023C070);
    njPrintC(0x30015, STR_0023C078);
    return gDebugMenu2Cursor + 1;
}
