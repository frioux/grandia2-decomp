/* PARKED: 95.8%, same size. Only differs: the constants 12 and 0x100 sit in swapped registers (a0/a1) before the name width test, and 'move a1,a2' before func_0019FBF8 is scheduled earlier. */
#include "common.h"
#include "field_msg.h"

extern u8 D_00236DF9;  /* text color */
extern u16 D_00237292;
extern u8 D_002397C8[];

/* A request to render a line of text into video memory. */
typedef struct {
    u8 *font;
    s32 page;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 unk18;
    char *text;
    s32 unk20[4];
} TextRender;

void func_001926C8(s32 slot, u8 face);
//{
s32 func_00193500(s32 face, char *name);
//|
u16 func_00193500(u8 face, char *name);
//}
//{
void func_0019FBF8(TextRender *render, s32 length, s32 max);
//|
void func_0019FBF8(TextRender *render, u16 length, u16 max);
//|
void func_0019FBF8(TextRender *render, s16 length, s32 max);
//}

/* Puts `face` in portrait slot `index`; renders its name plate on the left. */
void MsgPortraitShow(u16 index, u8 face, u8 side) {
    char name[0x20];
    TextRender render;
    s32 length;
//{
//|
    TextRender *r = &render;
//}
//{
//|
    char *text = name;
//}
//{
//|
    u8 width = 12;
//}
//{
//|
    s32 w;
//}

    if (gPortraits[index].face == face && gPortraits[index].side == side && gPortraits[index].state == 1) {
        return;
    }
    if (face != 0xFF && side == 0 && gPortraits[index].face != face) {
        sysMemset(name, 0, 0x20);
        length = func_00193500(face, name);
        gPortraits[index].nameLength = length;
        if (gPortraits[index].named == 0xFF) {
            gPortraits[index].named = 0;
        } else {
            gPortraits[index].named++;
        }
        if (length != 0) {
            render.font = D_002397C8;
            if (gPortraits[index].named == 1) {
                render.page = 5;
            } else {
                render.page = 4;
            }
            render.height = 0x18;
            if (gPortraits[index].nameLength < 8) {
//{
                render.width = 0x100;
                render.x = (0x60 - gPortraits[index].nameLength * 12) >> 1;
            } else {
                render.x = 0;
                render.width = 0x100;
            }
//|
                render.x = (0x60 - gPortraits[index].nameLength * 12) >> 1;
                render.width = 0x100;
            } else {
                render.x = 0;
                render.width = 0x100;
            }
//|
                s32 x = (0x60 - gPortraits[index].nameLength * 12) >> 1;
                render.width = 0x100;
                render.x = x;
            } else {
                render.width = 0x100;
                render.x = 0;
            }
//}
            D_00237292 |= 2;
            render.unk18 = 0x100;
            render.y = 0;
            render.text = name;
            D_00236DF9 = 0xF;
//{
            func_0019FBF8(&render, length, length);
//|
            func_0019FBF8(&render, gPortraits[index].nameLength, length);
//|
            func_0019FBF8(&render, (u16)length, length);
//}
            D_00236DF9 = 0xF;
            D_00237292 &= ~2;
        }
    } else {
        gPortraits[index].nameLength = 0;
    }
    if (face < 0x30) {
        gPortraits[index].state = 1;
        gPortraits[index].side = side;
        gPortraits[index].face = face;
        if (gPortraits[index].loaded == 0xFF) {
            gPortraits[index].loaded = 0;
        } else {
            gPortraits[index].loaded++;
        }
        if (gPortraits[index].loaded == 1) {
            func_001926C8(index * 2 | 1, face);
        } else {
            func_001926C8(index * 2, face);
        }
    } else {
        gPortraits[index].face = 0xFF;
        gPortraits[index].state = 1;
        gPortraits[index].side = side;
    }
}
