/* Parked: score 115. Opens the picture of places, a step a frame. In the last loop the disc loads
 * the count of places a second time, before the loop, although nothing changed it (volatile here).
 * On the disc j is cleared before the test of the count, here behind it. Left over: the count's
 * address should get $a0 and the selected place $a2, and two float registers follow. From the
 * dumps: the address is a pseudo with no register that reload rebuilds in a free register and
 * inherits into the loop's head; $a0 holds the selected place here, so it takes $a1. Reload would
 * evict that if j (in $a1) were live at the count's load, but the first scheduling pass puts
 * `j = 0` after it wherever it is written (cleared before the test: 220). A walking copy of `open`
 * set ahead of the loop moves the place off $a0 but gives m $a2 (675). A plain for loop has both
 * loads up to the second cse pass, which makes the second a copy (625). Also no good: inline
 * search helpers, a second name for the count, do-while barriers round `j = 0`, levers, permuter. */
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
            list = gAreaMapPlaceList;
            open = gAreaMapPlaceOpen;
            if (gAreaMapPlaceCount > 0) { m = *(volatile s32 *) &gAreaMapPlaceCount; j = 0; do { do { if (*list == gAreaMapSelected && open[j] != 0) { gAreaMapCursor.target.x = gAreaMapCursor.base.x = gAreaMapCursor.trail[0].x = gAreaMapCursor.trail[0].x + gAreaMapPlaceSides[j] * 6; break; } list++; j++; } while (j < m); } while (0); }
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
