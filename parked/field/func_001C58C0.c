/* Score 910: opens the picture of places, a step a frame. Same size and shape;
 * the registers of the list and the open flags and the order of a few stores
 * differ. */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} NJS_POINT3;
typedef struct  {
    f32 x;
    f32 y;
} NJS_POINT2;
typedef struct NJS_TEXLIST NJS_TEXLIST;
typedef struct  {
    s16 sx;
    s16 sy;
    s16 cx;
    s16 cy;
    s16 u1;
    s16 v1;
    s16 u2;
    s16 v2;
    s16 texid;
    u16 attr;
} NJS_TEXANIM;
typedef struct  {
    NJS_POINT3 p;
    f32 sx;
    f32 sy;
    s32 ang;
    NJS_TEXLIST *tlist;
    NJS_TEXANIM *tanim;
} NJS_SPRITE;
typedef struct  {
    NJS_POINT2 *p;
    void *col;
    void *tex;
    u32 num;
} NJS_POINT2COL;
typedef struct  {
    f32 unk0;
    f32 unk4;
    f32 x;
    f32 y;
    f32 spriteY;
} ScreenScale;
extern ScreenScale gScreenScale[];
extern s32 gScreenScaleIndex;

typedef struct  {
    s32 unk0;
    s32 width;
    s32 height;
    f32 x;
    f32 y;
    f32 alpha;
    f32 pri;
} MenuWindow;
typedef struct  {
    MenuWindow window;
    f32 dx;
    f32 dy;
    s32 frames;
} MovingWindow;
void DrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);
void ScreenUnscalePoint(void *a, void *b, NJS_POINT2 *out);
s32 SplitDigits(s32 value, u8 *digits);
typedef struct  {
    void *texture;
    s32 page;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 stride;
    void *text;
} TextRender;
typedef struct  {
    void *filename;
    u32 attr;
    u32 texaddr;
} TexName;
typedef struct  {
    TexName *textures;
    u32 count;
} TexList;
typedef f32 Spot[8][2];
typedef struct  {
    f32 x;
    f32 y;
    f32 toX;
    f32 toY;
} Scroll;
typedef struct  {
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
extern Cursor D_00238630;
extern Spot D_00238490[];
extern u8 D_00237290;
extern u8 *D_00236E58;
extern u8 D_00236DF9;
extern volatile s32 D_00236E78;
extern u8 *D_00236E84;
extern TexName D_00239B70[];
extern TexList D_002397D8;
extern s32 *D_00246C18;
extern s32 *D_00246C1C;
extern s32 *D_00246C20;
extern s32 D_00246C24;
extern s32 D_00246C28;
extern u32 D_00246C2C;
extern volatile s32 D_00246C30;
extern Scroll D_00246C38;
extern s32 D_00246C48;
extern s32 D_00246C50[];
extern s32 D_00246C60[];
extern void *FieldHeapAlloc(s32 size);
extern s32 FieldHeapFree(void *block);
extern s32 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32));
extern s32 FieldReadState(s32 read);
extern s32 FieldReadSectors(s32 read);
extern void *FieldReadData(s32 read);
extern s32 FieldReadFree(s32 read);
extern s32 ScriptVarRead(s32 arg0, s32 var);
extern s32 MsgTextCopy(u16 id, u8 *out, s32 boxed);
extern void func_0019FE38();
extern s32 func_001A2048(TexList *list);
extern s32 func_001A3E50(s32 flag);

s32 func_001C58C0(void) {
    u8 before[0x40];
    s32 count = 0;
    f32 zero;
    s32 i;
    s32 n;
    s32 *list;
    s32 *open;
    switch (D_00238625) {
        case 0:
            (*((s32 (**)(s32)) 0x1003A4))(D_0023A354);
            D_00246C48 = 0;
            D_00246C30 = 1;
            D_00238618 = (D_00246C38.x = (D_0023861C = (D_00246C38.y = 0.0f)));
            D_00238614 = 0.5f;
            D_00238620 = 1.0f;
            D_00246C18 = FieldHeapAlloc(0x40);
            D_00246C1C = FieldHeapAlloc(0x40);
            D_00246C20 = FieldHeapAlloc(0x40);
            (*((void (**)(s32 *, s32, s32)) 0x10199C))(D_00246C18, 0, 0x40);
            (*((void (**)(s32 *, s32, s32)) 0x10199C))(D_00246C1C, 0, 0x40);
            (*((s32 (**)(s32 *, s32, s32)) 0x10199C))(D_00246C20, 0, 0x40);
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
            (*((void (**)(s32 *, void *, s32)) 0x1007B4))(copy, data, size >> 5);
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
            (*((s32 (**)(u8 *, s32, s32, s32, s32)) 0x100A18))(D_00236E84 + (i * 0x2C), D_00236E78, 0x8902, 0x200, 0x20);
            (*((s32 (**)(TexName *, u8 *, u32, s32)) 0x100A20))(&D_00239B70[i], D_00236E84 + (i * 0x2C), 0x8A100000 + i, 0x40800000);
        }
            D_002397D8.textures = D_00239B70;
            D_002397D8.count = 16;
            func_001A2048(&D_002397D8);
            D_00238625++;
            break;
            found:
        D_00238630.target.x = D_00238630.base.x = D_00238630.trail[0].x = D_00238630.trail[0].x + (D_00246C60[i] * 6);
            goto done;
        case 6:
            //{
            list = D_00246C18;
            open = D_00246C1C;
            //|
            open = D_00246C1C;
            list = D_00246C18;
            //}
            for (i = 0; i < 8; i++) {
            if ((D_00236E58[i / 4] >> (7 - ((i * 2) & 7))) & 1) {
                u8 buf[0x50];
                TextRender render;
                u8 after[0x40];
                //{
                *(list++) = i;
                //|
                *list = i;
                list++;
                //}
                if ((D_00236E58[i / 4] >> (7 - (((i * 2) + 1) & 7))) & 1) {
                    *open = 1;
                    D_00236DF9 = 0xF;
                } else {
                    *open = 0;
                    D_00236DF9 = 0xE;
                }
                //{
                open++;
                //|
                open += 1;
                //}
                (*((void (**)(s32 *, s32, s32)) 0x10199C))(buf, 0, 0x40);
                n = MsgTextCopy(i - 0x1FFF, buf, 1);
                D_00246C60[D_00246C28] = n;
                render.page = D_00246C24;
                render.width = n * 0x18;
                render.texture = &D_002397D8;
                render.stride = 0x200;
                render.height = 0x18;
                render.x = 0;
                render.y = 0;
                render.text = buf;
                func_0019FE38(&render, n);
                D_00246C24++;
                D_00246C28++;
            }
        }
            for (i = 0; i < 8; i++) {
            if ((D_00236E58[i / 4] >> (7 - ((i * 2) & 7))) & 1) {
                u8 buf[0x50];
                TextRender render;
                u8 after[0x40];
                D_00236DF9 = 0x3F;
                (*((void (**)(s32 *, s32, s32)) 0x10199C))(buf, 0, 0x40);
                n = MsgTextCopy(i - 0x1FFF, buf, 1);
                render.texture = &D_002397D8;
                render.page = count + 8;
                render.width = n * 0x18;
                render.height = 0x18;
                render.x = 0;
                render.y = 0;
                render.stride = 0x200;
                render.text = buf;
                func_0019FE38(&render, n);
                count++;
            }
        }
            D_00236DF9 = 0xF;
            zero = 0.0f;
            D_00246C38.y = zero;
            D_00246C38.x = zero;
            D_00246C38.toY = zero;
            D_00246C38.toX = zero;
            D_00238610 = 0;
            D_00238630.base.x = D_00238630.target.x = D_00238630.trail[0].x = (D_00238490[ScriptVarRead(1, 0x102) & 0xF][D_00246C2C][0] - D_00246C38.x) - zero;
            D_00238630.base.y = D_00238630.target.y = D_00238630.trail[0].y = (D_00238490[ScriptVarRead(1, 0x102) & 0xF][D_00246C2C][1] - D_00246C38.y) - 80.0f;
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
            D_00238630.trail[i].x = D_00238630.trail[0].x;
            D_00238630.trail[i].y = D_00238630.trail[0].y;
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
