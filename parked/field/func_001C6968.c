/* Score 785: 2 instructions longer than the disc. */
#include "common.h"

typedef struct {
    u8 pad0[8];
    u32 held;
    u8 padC[4];
    u32 pressed;
} Pad1C6968;

typedef f32 Spot1C6968[8][2];

extern s8 D_002397FD;
extern Pad1C6968 *gFieldPad;
extern s32 D_00239424;
extern f32 D_00238614;
extern u8 *D_00238628;
extern f32 D_00238630[];
extern u8 D_00238624;
extern s32 D_00238610;
extern Spot1C6968 D_00238490[];
extern s32 D_00246C2C;
extern s32 D_00246C48;
extern s32 D_00246C24;
extern s32 *D_00246C18;
extern s32 *D_00246C1C;
extern s32 D_00246C60[];
extern f32 D_00246C38[];
extern void MsgPlaySound(s32 id);
extern void MsgRequest(u16 id, s32 arg1);
extern s32 ScriptVarRead(s32 arg0, s32 var);

/* moves the cursor around a picture of places */
s32 func_001C6968(void) {
    f32 unused[24];
    s32 last = D_00246C2C;
    u32 pressed;
    s32 dir;
    s32 off;
    s32 i;
    s32 k;
    s32 j;
    s32 count;
    s32 *list;
    s32 *open;
    s32 next;

    if (D_00246C48 != 1) {
        if (D_002397FD == 1) {
            if (gFieldPad->held & 0x200) {
                return 1;
            }
        }
        if (D_00239424 >= 10) {
            goto input;
        }
        return 1;
    found:
        MsgPlaySound(2);
        MsgRequest(*(u16 *)&D_00246C2C - 0xFFF, 0);
        D_00246C48 = 1;
        D_00238614 = 1.0f;
        goto done;
    input:
        pressed = gFieldPad->pressed;
        if (pressed & 4) {
            count = D_00246C24;
            list = D_00246C18;
            open = D_00246C1C;
            for (i = 0; i < count; i++, list++) {
                if (*list == D_00246C2C && open[i] != 0) {
                    goto found;
                }
            }
        done:
            if (D_00246C48 == 1) {
                return 1;
            }
            goto fail;
        } else {
            dir = 0;
            if (pressed & 0x10) {
                dir = 1;
            }
            if (pressed & 0x20) {
                dir = 2;
            }
            if (pressed & 0x40) {
                dir = 3;
            }
            if (pressed & 0x80) {
                dir = 4;
            }
            if (dir == 0) {
                return 1;
            }
            open = D_00246C1C;
            for (k = 0; k < 4; k++) {
                list = D_00246C18;
                next = D_00238628[(ScriptVarRead(1, 0x102) << 7) + k + D_00246C2C * 16 + dir * 4 - 4];
                if (next == 0xFF) {
                    break;
                }
                next--;
                for (j = 0; j < D_00246C24; j++, list++) {
                    if (*list == next && open[j] != 0) {
                        D_00246C2C = next;
                        k = 4;
                        off = D_00246C60[j] * 6;
                        break;
                    }
                }
            }
            if (last == D_00246C2C) {
            fail:
                MsgPlaySound(4);
                return 1;
            }
            D_00238630[0x20] = D_00238490[ScriptVarRead(1, 0x102) & 0xF][D_00246C2C][0] - D_00246C38[0] - 0.0f + off;
            D_00238630[0x21] = D_00238490[ScriptVarRead(1, 0x102) & 0xF][D_00246C2C][1] - D_00246C38[1] - 80.0f;
            MsgPlaySound(1);
            D_00238624 = 0;
            D_00238610 = 0;
        }
    }
    return 1;
}
