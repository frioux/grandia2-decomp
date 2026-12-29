/*
 * The debug background page.
 */
#include "common.h"
#include "field_debug.h"

typedef struct {
    u8 pad0[2];
    s16 id;
    u8 pad4;
    u8 flags; /* 1: loaded, 2: shown */
    u8 pad6[2];
    f32 priority;
    f32 zoom;
    f32 rotation;
    f32 x;
    f32 y;
} Background;

extern char *gDebugBgLoadedNames[];
extern char *gDebugBgLoadActionNames[];
extern char *gDebugBgBit1Names[];
extern s32 gDebugBgCursor; /* row */
extern s32 gDebugBgCursorLine; /* cursor line */
extern s32 gDebugBgIndex; /* background shown */

extern s32 FldBgGetCount(void);
extern Background *FldBgGet(s32);
extern void FldBgLoadTextures(s32);
extern void FldBgReleaseTextures(s32);

/* "BG": shows and edits one background */
void DebugBgPage(void) {
    s32 count;
    Background *bg;

    count = FldBgGetCount();
    bg = FldBgGet(gDebugBgIndex);
    if (gFieldPad->held & PAD_Y) {
        if (!(gFieldPad->held & PAD_B)) {
            if (gFieldPad->pressed & PAD_UP) {
                gDebugBgCursor -= 1;
            }
            if (gFieldPad->pressed & PAD_DOWN) {
                gDebugBgCursor += 1;
            }
        }
        if (gDebugBgCursor >= 7) {
            gDebugBgCursor = 0;
        }
        if (gDebugBgCursor < 0) {
            gDebugBgCursor = 6;
        }
        if (bg == NULL) {
            gDebugBgCursor = 4;
        }
        switch (gDebugBgCursor) {
        case 0:
            gDebugBgCursorLine = 0;
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugBgIndex -= 1;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugBgIndex += 1;
            }
            if (gDebugBgIndex >= count) {
                gDebugBgIndex = count - 1;
            }
            if (gDebugBgIndex < 0) {
                gDebugBgIndex = 0;
            }
            break;
        case 1:
            gDebugBgCursorLine = 1;
            if (gFieldPad->pressed & PAD_B) {
                if (bg->flags & 1) {
                    FldBgReleaseTextures(bg->id);
                } else {
                    FldBgLoadTextures(bg->id);
                }
            }
            break;
        case 2:
            gDebugBgCursorLine = 2;
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                bg->flags ^= 2;
            }
            break;
        case 3: {
            f32 value = bg->priority;

            gDebugBgCursorLine = 4;
            if (gFieldPad->pressed & PAD_LEFT) {
                value -= value * 0.125f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                value += value * 0.125f;
            }
            bg->priority = value;
            break;
        }
        case 4: {
            f32 value = bg->zoom;

            gDebugBgCursorLine = 5;
            if (gFieldPad->pressed & PAD_LEFT) {
                value -= 0.1f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                value += 0.1f;
            }
            bg->zoom = value;
            break;
        }
        case 5:
            gDebugBgCursorLine = 6;
            if (gFieldPad->held & PAD_TRIGGER_R) {
                f32 x = bg->x;
                f32 y = bg->y;

                if (gFieldPad->pressed & PAD_LEFT) {
                    x -= 10.0f;
                }
                if (gFieldPad->pressed & PAD_RIGHT) {
                    x += 10.0f;
                }
                if (gFieldPad->pressed & PAD_DOWN) {
                    y -= 10.0f;
                }
                if (gFieldPad->pressed & PAD_UP) {
                    y += 10.0f;
                }
                bg->x = x;
                bg->y = y;
            }
            break;
        case 6:
            gDebugBgCursorLine = 7;
            if (gFieldPad->held & PAD_RIGHT) {
                bg->rotation += 1.0f;
            }
            if (gFieldPad->held & PAD_LEFT) {
                bg->rotation -= 1.0f;
            }
            break;
        }
    }
    bg = FldBgGet(gDebugBgIndex);
    njPrint(0xA0002, STR_0023F208);
    njPrintC((gDebugBgCursorLine + 5) | 0x10000, STR_0023F218);
    njPrint(0xA0003, STR_0023F220, count);
    njPrint(0x20005, STR_0023F230, gDebugBgIndex);
    if (bg != NULL) {
        njPrint(0xF0005, STR_0023F240, bg->id);
        njPrint(0x20006, STR_0023F250, gDebugBgLoadedNames[bg->flags & 1], gDebugBgLoadActionNames[bg->flags & 1]);
        njPrint(0x20007, STR_0023F260, gDebugBgBit1Names[DebugFlagBit(bg->flags, 1)]);
        njPrint(0x20008, STR_0023F270, (s8)bg->flags);
        njPrint(0x20009, STR_0023F280, bg->priority);
        njPrint(0x2000A, STR_0023F290, bg->zoom);
        njPrint(0x2000B, STR_0023F2A0, bg->x, bg->y);
        njPrint(0x2000C, STR_0023F2B8, bg->rotation);
    }
}
