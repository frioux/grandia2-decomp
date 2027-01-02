/* Parked: score 70. Opens the picture of places, a step a frame. Only registers and the place of one
 * load differ, all in the block before the last loop.
 * - ScriptVarRead returns u32 (its definition): with that gAreaMapSelected is s32, as its siblings have
 *   it. With s32 on both the score is 380 worse.
 * - The disc loads the count of places twice, for the test and again before the loop, although nothing
 *   changed it. A plain for loop, or an s32 `places`, makes the second a copy (cse2). With an s64
 *   `places` both loads stay, each in its place. That is a device, like the volatile load it replaces.
 * - The do-while round the test is a barrier to the first scheduling pass and only makes the score look
 *   better (70 against 335): the count is then loaded after the two pointers, which gives the address
 *   registers after it the disc's order. WITHOUT it every load is where the disc has it, and all that is
 *   wrong follows from the two things below. Experiment without it.
 * - 1. gAreaMapSelected must be in $a2 and is in $a0. An explicit `s32 *at = open;` walking copy, with
 *   `k = j * 4` computed between the two tests and used for gAreaMapPlaceSides, gives it $a2 and the
 *   loop its registers (330 without the barrier).
 * - 2. $f1 and $f2 are exchanged for the cursor's y, and the register for the list's address differs.
 *   Both are right when the first scheduling pass has one more load in that block, between the loads of
 *   the count and the list: `list` then falls behind `j = 0` ($a1 is taken) and `open` between the two
 *   subtractions. A dead load of any other global there (a volatile read, as a test) also puts the
 *   selected place in $a2, because the dead value takes $a0: one integer load explains 1 and 2. A float
 *   only explains 2. But it may not be in the final code, nor clobber $a0, which still holds the count's
 *   address for the second load. What that load was is open: the
 *   dead loads tried in plain C were all gone before that pass.
 * - The count is not one s32 local that lost its register and is reloaded from the global at its two
 *   uses: here only a pseudo used in a single basic block gets a REG_EQUIV note for memory (all 45 in
 *   the .lreg dump), and the guard and the loop are two blocks. Forced out of its register (-ffixed on
 *   the saved ones) such a local goes to the stack. Read between the x and the y and used as the bound
 *   only, it gives 295 without any device, but sits in $s4 and the second load is missing.
 * No good: each global read in this block also read into a local at the top of the function, of case 6
 * or before the loop, alone, in pairs and in threes (identical code); 440 pairs of ways to write the x
 * and y; the count or the selected place as a struct member, union, array or bit-field, with the
 * cursor as a union and the loads on either side of its stores (the second load is always a copy);
 * equal arms on a test of any global here; padding gcse's table (0 to 63 pairs, no change), the
 * aliases D_00246C24 and D_00246C20[1] for the count, unused tests on the count, the selected place and the cursor before the loop, equal
 * arms round each statement (170 at best, with the bound a copy), volatile pointers (235), real outer
 * loops (410), other widths for j, the bound and the selected place, a variable for the selected
 * place, `n` for *list (225), levers, permuter (from the barrier-free forms: 170 and 210). */
#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    void *texture;
    s32 page;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 stride;
    void *text;
} TextRender;

typedef struct {
    void *filename;
    u32 attr;
    u32 texaddr;
} TexName;

typedef struct {
    TexName *textures;
    u32 count;
} TexList;
typedef f32 Spot[8][2];

typedef struct {
    f32 x;
    f32 y;
    f32 toX;
    f32 toY;
} Scroll;

typedef struct {
    NJS_POINT2 trail[16];
    NJS_POINT2 target;
    NJS_POINT2 base;
} Cursor;

extern s8 D_00238625;
extern s32 gFieldMenuDir;
extern f32 gAreaMapCursorAlpha;
extern f32 gAreaMapCursorRed;
extern f32 gAreaMapCursorGreen;
extern f32 gAreaMapCursorBlue;
extern s32 gAreaMapCursorPhase;
extern u8 *gAreaMapLinks;
extern Cursor gAreaMapCursor;
extern Spot gAreaMapSpots[];
extern u8 gTextEdgeStyle;
extern u8 *gSaveSystemFlags6Ptr;
extern u8 gMsgTextColor;
extern s32 gTextWork;
extern struct Info { u8 pad[0x2C]; } *gTextTexInfo;
extern TexName gMenuTextTexNames[];
extern TexList gMenuTextTexList;
extern s32 *gAreaMapPlaceList;
extern s32 *gAreaMapPlaceOpen;
extern s32 *gAreaMapWork;
extern s32 gAreaMapPlaceCount;
extern s32 D_00246C28;
extern s32 gAreaMapSelected;
extern s32 gAreaMapShown;
extern Scroll gMenuScroll;
extern s32 gAreaMapChosen;
extern s32 D_00246C50[];
extern s32 gAreaMapPlaceSides[];
extern void *FieldHeapAlloc(s32 size);
extern void FieldHeapFree(void *block);
extern u8 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32));
extern s32 FieldReadState(s32 read);
extern s32 FieldReadSectors(s32 read);
extern void *FieldReadData(s32 read);
extern s32 FieldReadFree(s32 read);
extern u32 ScriptVarRead(u8 width, u16 offset);
extern s32 MsgTextCopy(u16 id, u8 *out, s32 boxed);
extern void TextRenderSjisString();
extern s32 MenuLoadTexture(TexList *list);
extern void MenuScreenFade(s32 flag);

s32 AreaMapOpen(void) {
    u8 before[0x40];
    s32 count = 0;
    f32 zero;
    s32 i;
    s32 n;
    switch (D_00238625) {
        case 0:
            gdFsSetDir(gFieldMenuDir);
            gAreaMapChosen = 0;
            gAreaMapShown = 1;
            gAreaMapCursorAlpha = 0.5f;
            gAreaMapCursorRed = gMenuScroll.x = gMenuScroll.y = 0.0f;
            gAreaMapCursorGreen = 0.0f;
            gAreaMapCursorBlue = 1.0f;
            gAreaMapPlaceList = FieldHeapAlloc(0x40);
            gAreaMapPlaceOpen = FieldHeapAlloc(0x40);
            gAreaMapWork = FieldHeapAlloc(0x40);
            (*(void (**)(s32 *, s32, s32))memsetSlot)(gAreaMapPlaceList, 0, 0x40);
            (*(void (**)(s32 *, s32, s32))memsetSlot)(gAreaMapPlaceOpen, 0, 0x40);
            (*(s32 (**)(s32 *, s32, s32))memsetSlot)(gAreaMapWork, 0, 0x40);
            gAreaMapPlaceCount = D_00246C28 = 0;
            gAreaMapSelected = ScriptVarRead(1, 0x104);
            gTextEdgeStyle = 1;
            D_00238625++;
            break;
        case 1:
            D_00246C50[0] = FieldReadStart(0xA3, 0, FieldHeapAlloc);
            D_00238625++;
            break;
        case 2: {
            s32 read = D_00246C50[D_00238625 - 2];
            s32 size;
            void *copy;
            void *data;
            if (FieldReadState(read) != 2) {
                break;
            }
            size = FieldReadSectors(read) << 11;
            copy = FieldHeapAlloc(size);
            data = FieldReadData(read);
            (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(copy, data, size >> 5);
            FieldHeapFree(data);
            gAreaMapLinks = copy;
            FieldReadFree(read);
            D_00238625++;
            break;
        }
        case 3:
            D_00238625++;
            break;
        case 4:
            D_00238625++;
            break;
        case 5:
            for (i = 0; i < 16; i++) {
            (*(s32 (**)(u8 *, s32, s32, s32, s32))njSetTextureInfoSlot)(&gTextTexInfo[i], gTextWork, 0x8902, 0x200, 0x20);
            (*(s32 (**)(TexName *, u8 *, u32, s32))njSetTextureNameSlot)(&gMenuTextTexNames[i], &gTextTexInfo[i], 0x8A100000 + i, 0x40800000);
        }
            gMenuTextTexList.textures = gMenuTextTexNames;
            gMenuTextTexList.count = 16;
            MenuLoadTexture(&gMenuTextTexList);
            D_00238625++;
            break;
        case 6: {
            s32 *list;
            s32 *open;
            s32 j;
            s64 places; /* 64 bits: see above */

            list = gAreaMapPlaceList;
            open = gAreaMapPlaceOpen;
            for (i = 0; i < 8; i++) {
            if ((gSaveSystemFlags6Ptr[i / 4] >> (7 - ((i * 2) & 7))) & 1) {
                u8 buf[0x50];
                TextRender render;
                u8 after[0x40];
                *list++ = i;
                if ((gSaveSystemFlags6Ptr[i / 4] >> (7 - (((i * 2) + 1) & 7))) & 1) {
                    *open++ = 1;
                    gMsgTextColor = 0xF;
                } else {
                    *open++ = 0;
                    gMsgTextColor = 0xE;
                }
                (*(void (**)(s32 *, s32, s32))memsetSlot)(buf, 0, 0x40);
                n = MsgTextCopy(i - 0x1FFF, buf, 1);
                gAreaMapPlaceSides[D_00246C28] = n;
                render.page = gAreaMapPlaceCount;
                render.width = n * 0x18;
                render.texture = &gMenuTextTexList;
                render.stride = 0x200;
                render.height = 0x18;
                render.x = 0;
                render.y = 0;
                render.text = buf;
                TextRenderSjisString(&render, n);
                gAreaMapPlaceCount++;
                D_00246C28++;
            }
        }
            for (i = 0; i < 8; i++) {
            if ((gSaveSystemFlags6Ptr[i / 4] >> (7 - ((i * 2) & 7))) & 1) {
                u8 buf[0x50];
                TextRender render;
                u8 after[0x40];
                gMsgTextColor = 0x3F;
                (*(void (**)(s32 *, s32, s32))memsetSlot)(buf, 0, 0x40);
                n = MsgTextCopy(i - 0x1FFF, buf, 1);
{
                render.texture = &gMenuTextTexList;
                render.page = count;
                render.page += 8;
                render.width = n * 0x18;
                render.height = 0x18;
                render.x = 0;
                render.y = 0;
                render.stride = 0x200;
                render.text = buf;
                TextRenderSjisString(&render, n);
                n = count; n++; count = n;
}
            }
        }
            gMsgTextColor = 0xF;
            zero = 0.0f;
            gMenuScroll.y = zero;
            gMenuScroll.x = zero;
            gMenuScroll.toY = zero;
            gMenuScroll.toX = zero;
            gAreaMapCursorPhase = 0;
            gAreaMapCursor.base.x = gAreaMapCursor.target.x = gAreaMapCursor.trail[0].x = (gAreaMapSpots[ScriptVarRead(1, 0x102) & 0xF][gAreaMapSelected][0] - gMenuScroll.x) - zero;
            gAreaMapCursor.base.y = gAreaMapCursor.target.y = gAreaMapCursor.trail[0].y = (gAreaMapSpots[ScriptVarRead(1, 0x102) & 0xF][gAreaMapSelected][1] - gMenuScroll.y) - 80.0f;
            open = gAreaMapPlaceOpen;
            list = gAreaMapPlaceList;
            j = 0;
            places = gAreaMapPlaceCount;
            do {
                if (places > 0) {
                    do {
                        if (*list == gAreaMapSelected && open[j] != 0) {
                            gAreaMapCursor.target.x = gAreaMapCursor.base.x = gAreaMapCursor.trail[0].x = gAreaMapCursor.trail[0].x + gAreaMapPlaceSides[j] * 6;
                            break;
                        }
                        list++;
                        j++;
                    } while (j < gAreaMapPlaceCount);
                }
            } while (0);
        for (i = 1; i < 16; i++) {
            gAreaMapCursor.trail[i].x = gAreaMapCursor.trail[0].x;
            gAreaMapCursor.trail[i].y = gAreaMapCursor.trail[0].y;
        }
            D_00238625++;
            break;
        }
    }
    if (D_00238625 == 7) {
        D_00238625 = 0;
        MenuScreenFade(0);
        return 1;
    }
    return 0;
}
