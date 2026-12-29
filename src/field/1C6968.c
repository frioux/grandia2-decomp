#include "common.h"
#include "field_pad.h"

typedef f32 Spot1C6968[8][2];

extern s8 gDebugEnabled;
extern s32 gFieldPlayFrames;
extern f32 gAreaMapCursorAlpha;
extern u8 *gAreaMapLinks;
extern f32 gAreaMapCursor[];
extern u8 gAreaMapCursorSettled;
extern s32 gAreaMapCursorPhase;
extern Spot1C6968 gAreaMapSpots[];
extern s32 gAreaMapSelected;
extern s32 gAreaMapChosen;
extern s32 gAreaMapPlaceCount;
extern s32 *gAreaMapPlaceList;
extern s32 *gAreaMapPlaceOpen;
extern s32 gAreaMapPlaceSides[];
extern f32 gMenuScroll[];
extern void MsgPlaySound(s32 id);
extern void MsgRequest(u16 id, s32 arg1);
extern s32 ScriptVarRead(s32 arg0, s32 var);

/* moves the cursor around a picture of places */
s32 AreaMapInput(void) {
    f32 unused[24];
    s32 last = gAreaMapSelected;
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

    if (gAreaMapChosen != 1) {
        if (gDebugEnabled == 1) {
            if (gFieldPad->held & 0x200) {
                return 1;
            }
        }
        if (gFieldPlayFrames >= 10) {
            goto input;
        }
        return 1;
    found:
        MsgPlaySound(2);
        MsgRequest(*(u16 *)&gAreaMapSelected - 0xFFF, 0);
        gAreaMapChosen = 1;
        gAreaMapCursorAlpha = 1.0f;
        goto done;
    input:
        pressed = gFieldPad->pressed;
        if (pressed & 4) {
            count = gAreaMapPlaceCount;
            list = gAreaMapPlaceList;
            open = gAreaMapPlaceOpen;
            for (j = 0; j < count; list++, j++) {
                if (*list == gAreaMapSelected && open[j] != 0) {
                    goto found;
                }
            }
        done:
            if (gAreaMapChosen == 1) {
                goto out;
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
                goto out;
            }
            open = gAreaMapPlaceOpen;
            for (k = 0; k < 4; k++) {
                list = gAreaMapPlaceList;
                next = gAreaMapLinks[(dir * 4 + gAreaMapSelected * 16) + ((ScriptVarRead(1, 0x102) << 7) + k) - 4];
                if (next == 0xFF) {
                    break;
                }
                next--;
                for (j = 0; j < gAreaMapPlaceCount; j++, list++) {
                    if (*list == next && open[j] != 0) {
                        gAreaMapSelected = next;
                        k = 4;
                        off = gAreaMapPlaceSides[j] * 6;
                        break;
                    }
                }
            }
            if (last == gAreaMapSelected) {
            fail:
                MsgPlaySound(4);
                return 1;
            }
            gAreaMapCursor[0x20] = gAreaMapSpots[ScriptVarRead(1, 0x102) & 0xF][gAreaMapSelected][0] - gMenuScroll[0] - 0.0f + off;
            gAreaMapCursor[0x21] = gAreaMapSpots[ScriptVarRead(1, 0x102) & 0xF][gAreaMapSelected][1] - gMenuScroll[1] - 80.0f;
            MsgPlaySound(1);
            gAreaMapCursorSettled = 0;
            gAreaMapCursorPhase = 0;
        }
    }
out:
    return 1;
}
