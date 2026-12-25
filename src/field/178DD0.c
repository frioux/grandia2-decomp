#include "common.h"
#include "field_debug.h"

extern s32 D_00236468;
extern s32 gDebugTopCursor;
extern char D_0023BE60[]; /* the cursor mark */
extern s32 gDebugMenu1Cursor;
extern s32 gDebugMenu2Cursor;

s32 func_00178DD0(void) {
    return D_00236468;
}

/* the top menu: the debug sub menus and tools */
s32 DebugTopMenu(void) {
    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            gDebugTopCursor -= 1;
        }
        if (gFieldPad->pressed & 0x20) {
            gDebugTopCursor += 1;
        }
        if (gDebugTopCursor >= 7) {
            gDebugTopCursor = 0;
        }
        if (gDebugTopCursor < 0) {
            gDebugTopCursor = 6;
        }
    }
    DebugPuts((gDebugTopCursor + 4) | 0x20000, D_0023BE60);
    DebugPuts(0x20002, STR_0023BE68);
    DebugPuts(0x30004, STR_0023BE78);
    DebugPuts(0x30005, STR_0023BE88);
    DebugPuts(0x30006, STR_0023BE98);
    DebugPuts(0x30007, STR_0023BEA8);
    DebugPuts(0x30008, STR_0023BEB8);
    DebugPuts(0x30009, STR_0023BEC8);
    DebugPuts(0x3000A, STR_0023BED0);
    return gDebugTopCursor + 1;
}

/* "DEBUG SUB MENU 1": camera, light, performance, program call, map jump, ... */
s32 DebugMenu1(void) {
    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            gDebugMenu1Cursor -= 1;
        }
        if (gFieldPad->pressed & 0x20) {
            gDebugMenu1Cursor += 1;
        }
        if (gDebugMenu1Cursor >= 16) {
            gDebugMenu1Cursor = 0;
        }
        if (gDebugMenu1Cursor < 0) {
            gDebugMenu1Cursor = 15;
        }
    }
    DebugPuts((gDebugMenu1Cursor + 4) | 0x20000, D_0023BE60);
    DebugPuts(0x20002, STR_0023BEE0);
    DebugPuts(0x30004, STR_0023BEF8);
    DebugPuts(0x30005, STR_0023BF00);
    DebugPuts(0x30006, STR_0023BF08);
    DebugPuts(0x30007, STR_0023BF18);
    DebugPuts(0x30008, STR_0023BF28);
    DebugPuts(0x30009, STR_0023BF38);
    DebugPuts(0x3000A, STR_0023BF40);
    DebugPuts(0x3000B, STR_0023BF48);
    DebugPuts(0x3000C, STR_0023BF50);
    DebugPuts(0x3000D, STR_0023BF58);
    DebugPuts(0x3000E, STR_0023BF60);
    DebugPuts(0x3000F, STR_0023BF68);
    DebugPuts(0x30010, STR_0023BF78);
    DebugPuts(0x30011, STR_0023BF80);
    DebugPuts(0x30012, STR_0023BF90);
    DebugPuts(0x30013, STR_0023BF98);
    return gDebugMenu1Cursor + 1;
}

/* "DEBUG SUB MENU 2": sound, memory, display mode, file mode, ... */
s32 DebugMenu2(void) {
    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            gDebugMenu2Cursor -= 1;
        }
        if (gFieldPad->pressed & 0x20) {
            gDebugMenu2Cursor += 1;
        }
        if (gDebugMenu2Cursor >= 18) {
            gDebugMenu2Cursor = 0;
        }
        if (gDebugMenu2Cursor < 0) {
            gDebugMenu2Cursor = 17;
        }
    }
    DebugPuts((gDebugMenu2Cursor + 4) | 0x20000, D_0023BE60);
    DebugPuts(0x20002, STR_0023BFA0);
    DebugPuts(0x30004, STR_0023BFB8);
    DebugPuts(0x30005, STR_0023BFC0);
    DebugPuts(0x30006, STR_0023BFC8);
    DebugPuts(0x30007, STR_0023BFD8);
    DebugPuts(0x30008, STR_0023BFE8);
    DebugPuts(0x30009, STR_0023BFF0);
    DebugPuts(0x3000A, STR_0023C000);
    DebugPuts(0x3000B, STR_0023C010);
    DebugPuts(0x3000C, STR_0023C018);
    DebugPuts(0x3000D, STR_0023C020);
    DebugPuts(0x3000E, STR_0023C028);
    DebugPuts(0x3000F, STR_0023C038);
    DebugPuts(0x30010, STR_0023C048);
    DebugPuts(0x30011, STR_0023C050);
    DebugPuts(0x30012, STR_0023C060);
    DebugPuts(0x30013, STR_0023C068);
    DebugPuts(0x30014, STR_0023C070);
    DebugPuts(0x30015, STR_0023C078);
    return gDebugMenu2Cursor + 1;
}
