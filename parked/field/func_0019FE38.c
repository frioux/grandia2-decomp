/* Not matching yet: score 480. Differences left: the disc keeps 0x7C (not the
 * address of D_00236DF8) in s8, reloads `code` after storing it, and uses
 * other temporaries for the width sum. */
#include "common.h"
#include "field_text.h"

extern u16 D_00237292;
extern s32 D_00236E78;
extern s32 D_00236E80;
extern u8 D_00236DF8[];

void func_001A08A8(s32 texture, s32 value, s32 size);
void func_001A0908(u16 code, s32 stride, s32 x, s32 y);
s32 func_0019EBB8(u16 code);
void func_0019EBC8(u16 *code, s32 *left, s32 *right);
void func_0019EEA0(TextRender *render);

void func_0019FE38(TextRender *render, s32 length) {
    u16 code;
    s32 left;
    s32 right;
    s32 width;
    u32 c;
    s32 count = 0;
    s32 column = 0;
    s32 row = 0;
    u8 *p = render->text;
    if (D_00237292 & 2) {
        func_001A08A8(D_00236E80, 0, render->stride * 0x30);
    } else {
        func_001A08A8(D_00236E78, 0, render->stride * 0x30);
    }
    if (p == ((void *) 0)) {
        func_0019EEA0(render);
        return;
    }
    while ((p[0] == 0x20) && (p[1] < 0xF0)) {
        length--;
        p++;
        if (length <= 0) {
            break;
        }
    }
    if (length > 0) {
        do {
            if ((p[1] >= 0xF0) && ((count + 1) < length)) {
                code = p[1];
                c = p[0] + (code << 8);
                p += 2;
            } else {
                if (p[0] < 0x20) {
                    break;
                }
                c = p[0];
                if (p[1] == 0) {
                    p += 2;
                } else {
                    p++;
                }
            }
            code = c;
            if (code == 0x7C) {
                count++;
            } else {
                func_0019EBC8(&code, &left, &right);
                if (column != 0) {
                    column -= left;
                }
                if (D_00237292 & 2) {
                    func_001A0908(code, render->stride, (column * 0xC) + render->x, 0);
                } else {
                    func_001A0908(code, render->stride, column + (row * 0xC), 0);
                }
                D_00236DF8[0] = func_0019EBB8(code);
                c = 3;
                if (D_00236DF8[0] == 0) {
                    width = left + right;
                    count += 2;
                    if (((u32) (width + c)) >= 0x1A) {
                        column += 0x18;
                    } else {
                        column = (column + c) + width;
                    }
                } else {
                    width = left + right;
                    do {
                    } while (0);
                    count++;
                    if (((u32) (width + c)) >= 0xE) {
                        column += 0xE;
                    } else {
                        column = (column + c) + width;
                    }
                }
                if ((p[0] == 0xD) && (p[1] == 7)) {
                    p += 2;
                    row++;
                }
            }
        }
        while (count < length);
    }
    if (D_00237292 & 2) {
        render->x = 0;
    }
    func_0019EEA0(render);
}
