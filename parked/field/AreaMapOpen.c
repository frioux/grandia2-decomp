/* Parked: score 70. Opens the picture of places, a step a frame. Only registers and the place of one
 * load differ, all in the block before the last loop.
 * - The disc loads the count of places twice, for the test and again before the loop, although nothing
 *   changed it (volatile here). A plain for loop has both loads up to the second cse pass, which makes
 *   the second a copy (635). Without volatile the two loads also survive if the variable tested is set
 *   again before the loop: `if (places > 0) { places = 0; do ...` (80 with an empty do-while in front
 *   of the test). The dead store is dropped, but cse no longer knows a register with the count.
 * - Left over: gAreaMapSelected should be in $a2 and is in $a0. Everything else follows: reload hands
 *   out $v1, $a0, $a3, $v1 in turn for the addresses of the selected place, the count, the list and
 *   `open`, and takes $a1 when $a0 is busy. The selected place is allocated after the walking copy of
 *   `open` ($a0) and j ($a1), so it gets $a2 if it conflicts with both: the copy of `open` would have
 *   to be made before the last use of the selected place, its copy to $v1. loop.c emits the hoisted
 *   load first and the walking pointer after it. In the for loop the tested count is live there too
 *   and sits in $a0, which is why that one has $a2 right.
 * - The do-while round the test is a barrier to the first scheduling pass, so the count is loaded after
 *   the two pointers (the disc loads it before them). Without it the count is loaded in the right place
 *   but the score is 115.
 * No good: an explicit walking copy of `open` (the count takes $a2, 675), inline search helpers that
 * return the index, with every order of arguments, or that do it all, outer loops that always break
 * (520), gAreaMapPlaceCount volatile everywhere (265), `open` and `list` also used for the blocks of
 * case 2 (they have the same registers there; no change), 16000 combinations of statement orders and do-while
 * barriers, levers, permuter. */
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
extern u32 gAreaMapSelected;
extern s32 gAreaMapShown;
extern Scroll gMenuScroll;
extern s32 gAreaMapChosen;
extern s32 D_00246C50[];
extern s32 gAreaMapPlaceSides[];
extern void *FieldHeapAlloc(s32 size);
extern void FieldHeapFree(void *block);
extern s32 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32));
extern s32 FieldReadState(s32 read);
extern s32 FieldReadSectors(s32 read);
extern void *FieldReadData(s32 read);
extern s32 FieldReadFree(s32 read);
extern s32 ScriptVarRead(s32 arg0, s32 var);
extern s32 MsgTextCopy(u16 id, u8 *out, s32 boxed);
extern void TextRenderSjisString();
extern s32 MenuLoadTexture(TexList *list);
extern s32 MenuScreenFade(s32 flag);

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
            s32 m;
            s32 places;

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
                    m = *(volatile s32 *) &gAreaMapPlaceCount;
                    do {
                        if (*list == gAreaMapSelected && open[j] != 0) {
                            gAreaMapCursor.target.x = gAreaMapCursor.base.x = gAreaMapCursor.trail[0].x = gAreaMapCursor.trail[0].x + gAreaMapPlaceSides[j] * 6;
                            break;
                        }
                        list++;
                        j++;
                    } while (j < m);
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
