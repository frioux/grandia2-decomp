/* Score 910: opens the picture of places, a step a frame. Same size and shape;
 * the registers of the list and the open flags and the order of a few stores
 * differ. */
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
extern s32 D_0023A354;
extern f32 D_00238614;
extern f32 D_00238618;
extern f32 D_0023861C;
extern f32 D_00238620;
extern s32 D_00238610;
extern u8 *D_00238628;
extern Cursor gAreaMapCursor;
extern Spot D_00238490[];
extern u8 D_00237290;
extern u8 *D_00236E58;
extern u8 gMsgTextColor;
extern volatile s32 gTextWork;
extern u8 *gTextTexInfo;
extern TexName gMenuTextTexNames[];
extern TexList gMenuTextTexList;
extern s32 *D_00246C18;
extern s32 *D_00246C1C;
extern s32 *D_00246C20;
extern s32 D_00246C24;
extern s32 D_00246C28;
extern u32 D_00246C2C;
extern volatile s32 D_00246C30;
extern Scroll gMenuScroll;
extern s32 D_00246C48;
extern s32 D_00246C50[];
extern s32 D_00246C60[];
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
extern s32 func_001A3E50(s32 flag);

s32 AreaMapOpen(void) {
    u8 before[0x40];
    s32 count = 0;
    f32 zero;
    s32 i;
    s32 n;
    s32 *list;
    s32 *open;
    switch (D_00238625) {
        case 0:
            gdFsSetDir(D_0023A354);
            D_00246C48 = 0;
            D_00246C30 = 1;
            D_00238618 = (gMenuScroll.x = (D_0023861C = (gMenuScroll.y = 0.0f)));
            D_00238614 = 0.5f;
            D_00238620 = 1.0f;
            D_00246C18 = FieldHeapAlloc(0x40);
            D_00246C1C = FieldHeapAlloc(0x40);
            D_00246C20 = FieldHeapAlloc(0x40);
            (*(void (**)(s32 *, s32, s32))memsetSlot)(D_00246C18, 0, 0x40);
            (*(void (**)(s32 *, s32, s32))memsetSlot)(D_00246C1C, 0, 0x40);
            (*(s32 (**)(s32 *, s32, s32))memsetSlot)(D_00246C20, 0, 0x40);
            D_00246C28 = 0;
            D_00246C24 = 0;
            D_00246C2C = ScriptVarRead(1, 0x104);
            D_00237290 = 1;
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
            D_00238628 = copy;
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
            (*(s32 (**)(u8 *, s32, s32, s32, s32))njSetTextureInfoSlot)(gTextTexInfo + (i * 0x2C), gTextWork, 0x8902, 0x200, 0x20);
            (*(s32 (**)(TexName *, u8 *, u32, s32))njSetTextureNameSlot)(&gMenuTextTexNames[i], gTextTexInfo + (i * 0x2C), 0x8A100000 + i, 0x40800000);
        }
            gMenuTextTexList.textures = gMenuTextTexNames;
            gMenuTextTexList.count = 16;
            MenuLoadTexture(&gMenuTextTexList);
            D_00238625++;
            break;
            found:
        gAreaMapCursor.target.x = gAreaMapCursor.base.x = gAreaMapCursor.trail[0].x = gAreaMapCursor.trail[0].x + (D_00246C60[i] * 6);
            goto done;
        case 6:
            list = D_00246C18;
            open = D_00246C1C;
            for (i = 0; i < 8; i++) {
            if ((D_00236E58[i / 4] >> (7 - ((i * 2) & 7))) & 1) {
                u8 buf[0x50];
                TextRender render;
                u8 after[0x40];
                *(list++) = i;
                if ((D_00236E58[i / 4] >> (7 - (((i * 2) + 1) & 7))) & 1) {
                    *open = 1;
                    gMsgTextColor = 0xF;
                } else {
                    *open = 0;
                    gMsgTextColor = 0xE;
                }
                open++;
                (*(void (**)(s32 *, s32, s32))memsetSlot)(buf, 0, 0x40);
                n = MsgTextCopy(i - 0x1FFF, buf, 1);
                D_00246C60[D_00246C28] = n;
                render.page = D_00246C24;
                render.width = n * 0x18;
                render.texture = &gMenuTextTexList;
                render.stride = 0x200;
                render.height = 0x18;
                render.x = 0;
                render.y = 0;
                render.text = buf;
                TextRenderSjisString(&render, n);
                D_00246C24++;
                D_00246C28++;
            }
        }
            for (i = 0; i < 8; i++) {
            if ((D_00236E58[i / 4] >> (7 - ((i * 2) & 7))) & 1) {
                u8 buf[0x50];
                TextRender render;
                u8 after[0x40];
                gMsgTextColor = 0x3F;
                (*(void (**)(s32 *, s32, s32))memsetSlot)(buf, 0, 0x40);
                n = MsgTextCopy(i - 0x1FFF, buf, 1);
                render.texture = &gMenuTextTexList;
                render.page = count + 8;
                render.width = n * 0x18;
                render.height = 0x18;
                render.x = 0;
                render.y = 0;
                render.stride = 0x200;
                render.text = buf;
                TextRenderSjisString(&render, n);
                count++;
            }
        }
            gMsgTextColor = 0xF;
            zero = 0.0f;
            gMenuScroll.y = zero;
            gMenuScroll.x = zero;
            gMenuScroll.toY = zero;
            gMenuScroll.toX = zero;
            D_00238610 = 0;
            gAreaMapCursor.base.x = gAreaMapCursor.target.x = gAreaMapCursor.trail[0].x = (D_00238490[ScriptVarRead(1, 0x102) & 0xF][D_00246C2C][0] - gMenuScroll.x) - zero;
            gAreaMapCursor.base.y = gAreaMapCursor.target.y = gAreaMapCursor.trail[0].y = (D_00238490[ScriptVarRead(1, 0x102) & 0xF][D_00246C2C][1] - gMenuScroll.y) - 80.0f;
            list = D_00246C18;
            open = D_00246C1C;
            do {
        }
        while (0);
            for (i = 0; i < D_00246C24; i++, list++) {
            if (((*list) == D_00246C2C) && (open[i] != 0)) {
                goto found;
            }
        }
            done:
        for (i = 1; i < 16; i++) {
            gAreaMapCursor.trail[i].x = gAreaMapCursor.trail[0].x;
            gAreaMapCursor.trail[i].y = gAreaMapCursor.trail[0].y;
        }
            D_00238625++;
            break;
    }
    if (D_00238625 == 7) {
        D_00238625 = 0;
        func_001A3E50(0);
        return 1;
    }
    return 0;
}
