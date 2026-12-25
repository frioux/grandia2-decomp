/* PARKED: close in shape; the order the box is set up in and the registers
 * of the measuring loop differ. */
#include "common.h"

typedef struct {
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 u;
    s32 v;
    s32 stride;
    u8 *text;
} Box;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 x;
    u16 row;
} Pen;

extern Pen D_00236CE8;
extern u8 D_00236DF8;

s32 func_0019EBB8(u16 code);
void func_0019EBC8(u16 *code, s32 *left, s32 *right);
void func_0019EEA0(Box *box);
void func_001A0908(u16 code, s32 stride, s32 x, s32 y);

u8 *func_0019F308(Box *box) {
    u16 code;
    s32 left;
    s32 right;
    s32 glyphs = 0;
    u8 *p;

    box->height = 0x18;
    box->stride = 0x200;
    p = box->text;
    box->width = 0x18;
    do {
        if (p[1] < 0xF0) {
            code = *p++;
        } else {
            code = p[1];
            code = p[0] + (code << 8);
            p += 2;
        }
        func_0019EBC8(&code, &left, &right);
        if (D_00236CE8.x != 0) {
            D_00236CE8.x -= left;
        }
        box->u = D_00236CE8.x;
        box->v = D_00236CE8.row * 0xC;
        func_001A0908(code, 0x200, D_00236CE8.x, D_00236CE8.row * 0xC);
        D_00236DF8 = func_0019EBB8(code);
        if (D_00236DF8 == 0) {
            if ((u32)(left + right + 3) >= 0x1A) {
                D_00236CE8.x += 0x18;
            } else {
                D_00236CE8.x += 3 + (left + right);
            }
        } else {
            if ((u32)(left + right + 3) >= 0xE) {
                D_00236CE8.x += 0xE;
            } else {
                D_00236CE8.x += 3 + (left + right);
            }
        }
        if (*p == 0x1F) {
            p++;
            D_00236CE8.x = 0;
            D_00236CE8.row += 2;
        }
    } while (*p >= 0x20 && ++glyphs < 2);
    box->u = 0;
    box->v = 0;
    box->width = 0x1F8;
    box->height = 0x4A;
    func_0019EEA0(box);
    return p;
}
