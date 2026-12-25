#include "common.h"
#include "field_debug.h"

typedef struct {
    u8 pad0[2];
    s16 id;
    u8 pad4;
    u8 flags;
    u8 pad6[2];
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
} Background;

extern char *D_00236C08[];
extern char *D_00236C10[];
extern char *D_00236C18[];
extern s32 D_00236C20; /* row */
extern s32 D_00236C24; /* cursor line */
extern s32 D_00236C28; /* background shown */
extern s32 func_0021F6F0(void);
extern Background *func_0021F700(s32);
extern void func_0021F778(s32);
extern void func_0021F8C8(s32);

/* "BG": shows and edits one background */
void func_0018C890(void) {
    s32 count;
    Background *bg;

    count = func_0021F6F0();
    bg = func_0021F700(D_00236C28);
    if (gFieldPad->held & 0x200) {
        if (!(gFieldPad->held & 2)) {
            if (gFieldPad->pressed & 0x10) {
                D_00236C20 -= 1;
            }
            if (gFieldPad->pressed & 0x20) {
                D_00236C20 += 1;
            }
        }
        if (D_00236C20 >= 7) {
            D_00236C20 = 0;
        }
        if (D_00236C20 < 0) {
            D_00236C20 = 6;
        }
        if (bg == NULL) {
            D_00236C20 = 4;
        }
        switch (D_00236C20) {
        case 0:
            D_00236C24 = 0;
            if (gFieldPad->pressed & 0x40) {
                D_00236C28 -= 1;
            }
            if (gFieldPad->pressed & 0x80) {
                D_00236C28 += 1;
            }
            if (D_00236C28 >= count) {
                D_00236C28 = count - 1;
            }
            if (D_00236C28 < 0) {
                D_00236C28 = 0;
            }
            break;
        case 1:
            D_00236C24 = 1;
            if (gFieldPad->pressed & 2) {
                if (bg->flags & 1) {
                    func_0021F8C8(bg->id);
                } else {
                    func_0021F778(bg->id);
                }
            }
            break;
        case 2:
            D_00236C24 = 2;
            if (gFieldPad->pressed & 0xC0) {
                bg->flags ^= 2;
            }
            break;
        case 3: {
            f32 value = bg->unk8;

            D_00236C24 = 4;
            if (gFieldPad->pressed & 0x40) {
                value -= value * 0.125f;
            }
            if (gFieldPad->pressed & 0x80) {
                value += value * 0.125f;
            }
            bg->unk8 = value;
            break;
        }
        case 4: {
            f32 value = bg->unkC;

            D_00236C24 = 5;
            if (gFieldPad->pressed & 0x40) {
                value -= 0.1f;
            }
            if (gFieldPad->pressed & 0x80) {
                value += 0.1f;
            }
            bg->unkC = value;
            break;
        }
        case 5:
            D_00236C24 = 6;
            if (gFieldPad->held & 0x10000) {
                f32 x = bg->unk14;
                f32 y = bg->unk18;

                if (gFieldPad->pressed & 0x40) {
                    x -= 10.0f;
                }
                if (gFieldPad->pressed & 0x80) {
                    x += 10.0f;
                }
                if (gFieldPad->pressed & 0x20) {
                    y -= 10.0f;
                }
                if (gFieldPad->pressed & 0x10) {
                    y += 10.0f;
                }
                bg->unk14 = x;
                bg->unk18 = y;
            }
            break;
        case 6:
            D_00236C24 = 7;
            if (gFieldPad->held & 0x80) {
                bg->unk10 += 1.0f;
            }
            if (gFieldPad->held & 0x40) {
                bg->unk10 -= 1.0f;
            }
            break;
        }
    }
    bg = func_0021F700(D_00236C28);
    DebugPrintf(0xA0002, STR_0023F208);
    DebugPuts((D_00236C24 + 5) | 0x10000, STR_0023F218);
    DebugPrintf(0xA0003, STR_0023F220, count);
    DebugPrintf(0x20005, STR_0023F230, D_00236C28);
    if (bg != NULL) {
        DebugPrintf(0xF0005, STR_0023F240, bg->id);
        DebugPrintf(0x20006, STR_0023F250, D_00236C08[bg->flags & 1], D_00236C10[bg->flags & 1]);
        DebugPrintf(0x20007, STR_0023F260, D_00236C18[DebugFlagBit(bg->flags, 1)]);
        DebugPrintf(0x20008, STR_0023F270, (s8)bg->flags);
        DebugPrintf(0x20009, STR_0023F280, bg->unk8);
        DebugPrintf(0x2000A, STR_0023F290, bg->unkC);
        DebugPrintf(0x2000B, STR_0023F2A0, bg->unk14, bg->unk18);
        DebugPrintf(0x2000C, STR_0023F2B8, bg->unk10);
    }
}
