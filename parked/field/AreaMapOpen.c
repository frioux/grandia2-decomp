/* score 0, but NOT plausible source: x, the two tests in front of the last loop and the 64 bits of
 * `places` are stand-ins for code that is not known. Opens the picture of places, a step a frame.
 * - ScriptVarRead returns u32 (its definition): with that gAreaMapSelected is s32, as its siblings have it.
 * - The tests: their arms set only what is set again before it is read, so they leave nothing in the code,
 *   but they are branches while registers are given out (see movDrawFrame in parked/main). What the
 *   disc needs from them:
 *   - a float read with the count, the list and `open` and used inside the guard only (x): one more load
 *     there for the first scheduling pass, which gives $f1/$f2 and the addresses' registers;
 *   - an integer calculation inside the guard, after the second load of the count: its temporaries
 *     keep the selected place out of $a0;
 *   - enough code in the arms: with less, two addresses of case 5 exchange $s6 and $s7 (30).
 *   Arbitrary: the float can be the cursor's alpha, blue or trail[1].y, many arms do, and apart from the
 *   last point gAreaMapShown, D_00246C28 and open[selected] do as well as gAreaMapChosen.
 * - The disc loads the count twice, for the guard and after it, although nothing changed it. With an s32
 *   `places` the second is a copy of the first (290 at best, in 18000 forms with such tests). With an s64
 *   the two are different expressions to cse and both stay.
 * - Without tests: 335, or 70 with a do-while(0) round the guard, a barrier that only hides the reasons.
 * No good: globals read into locals at the top, folded aliases of the count, the count or the selected
 * place as a struct member, union, array or bit-field, equal arms (170), a count kept in one local (295),
 * padding gcse's table, levers, permuter. */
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
            s32 m;
            s64 places; /* 64 bits: see above */
            f32 x;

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
            x = gAreaMapCursorAlpha;
            places = gAreaMapPlaceCount;
            list = gAreaMapPlaceList;
            open = gAreaMapPlaceOpen;
            j = 0;
            if (places > 0) {
                m = gAreaMapPlaceCount;
                if (x > 0.0f) {
                    i = 0;
                    n = 1;
                    places = 0;
                }
                if (gAreaMapChosen % 4 > 1) {
                    i = m * 2 + 1;
                    n = i * 3;
                    places = n - 4;
                }
                do {
                    if (*list == gAreaMapSelected && open[j] != 0) {
                        gAreaMapCursor.target.x = gAreaMapCursor.base.x = gAreaMapCursor.trail[0].x = gAreaMapCursor.trail[0].x + gAreaMapPlaceSides[j] * 6;
                        break;
                    }
                    list++;
                    j++;
                } while (j < m);
            }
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
