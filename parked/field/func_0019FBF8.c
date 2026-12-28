/* PARKED at score 240: same size; v0/v1 swapped around the two-byte glyph read
 * and the wide-font test, and one branch-likely differs. */
#include "common.h"

typedef struct {
    u8 *font;
    s32 page;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 stride;
    u8 *text;
} TextRender;
extern u8 gMsgWideFont;
extern s32 gTextWork;
extern s32 D_00236E80;
extern u16 D_00237292;

u8 func_0019EBB8(s32 code);
void func_0019EEA0(TextRender *render);
void func_001A08A8(s32 texture, s32 value, s32 size);
void func_001A0908(s32 code, s32 stride, s32 x, s32 y);

void func_0019FBF8(TextRender *render, s32 length) {
    s32 newlines = 0;
    s32 count = 0;
    u8 *p = render->text;
    s32 code;
    if (D_00237292 & 2) {
        func_001A08A8(D_00236E80, 0, render->stride * 0x30);
    } else {
        func_001A08A8(gTextWork, 0, render->stride * 0x30);
    }
    if (p == 0) {
        func_0019EEA0(render);
        return;
    }
    while ((p[0] == 0x20) && (p[1] < 0xF0)) {
        p++;
        if ((--length) <= 0) {
            break;
        }
    }
    if (length > 0) {
        do {
            if ((p[1] >= 0xF0) && ((count + 1) < length)) {
                s8 high = p[1] & 0xFF;
                code = high;
                code = p[0] | (code << 8);
                p += 2;
            } else
                if (p[0] >= 0x20) {
                code = *(p++);
            } else {
                do {
                }
                while (0);
                break;
            }
            if (D_00237292 & 2) {
                func_001A0908(code, render->stride, (count * 0xC) + render->x, 0);
            } else {
                func_001A0908(code, render->stride, (count + newlines) * 0xC, 0);
            }
            gMsgWideFont = func_0019EBB8(code);
            if (gMsgWideFont == 0) {
                count += 2;
            } else {
                count++;
            }
            if ((p[0] == 0xD) && (p[1] == 7)) {
                p += 2;
                newlines++;
            }
        }
        while (count < length);
    }
    if (D_00237292 & 2) {
        render->x = 0;
    }
    func_0019EEA0(render);
}
