#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 w;
    s32 h;
    s32 x;
    s32 y;
    s32 row;
    u8 *text;
} Text17A190;

extern u16 D_0017FAD2;
extern u8 D_0017FC48;
extern s32 D_00182870;
extern s32 D_00182878;
extern u8 func_00179A30(u16);
extern void func_00179D18(Text17A190 *);
extern void func_0017A5D8(s32, s32, s32);
extern void func_0017A638(s32, s32, s32, s32);

/* draws n columns of a text into its page: two for a full character, one for a half */
void func_0017A190(Text17A190 *r, s32 n) {
    s32 line = 0;
    s32 col = 0;
    u8 *p = r->text;
    u16 code;
    u8 hi;

    if (D_0017FAD2 & 2) {
        func_0017A5D8(D_00182878, 0, r->row * 0x30);
    } else {
        func_0017A5D8(D_00182870, 0, r->row * 0x30);
    }
    if (p == NULL) {
        func_00179D18(r);
        return;
    }
    if (n > 0) {
        do {
            hi = p[1];
            if (hi >= 0xF0) {
                code = p[1];
                hi = p[0];
                code = hi | (code << 8);
                p++;
                p++;
            } else if (p[0] >= 0x20) {
                hi = *p;
                code = hi;
                p++;
            } else {
                break;
            }
            if (D_0017FAD2 & 2) {
                s32 row = r->row;

                func_0017A638(code, row, col * 0xC + r->x, 0);
            } else {
                s32 row = r->row;

                func_0017A638(code, row, (col + line) * 0xC, 0);
            }
            D_0017FC48 = func_00179A30(code);
            if (!D_0017FC48) {
                col += 2;
            } else {
                col++;
            }
            if (p[0] == 0xD && p[1] == 7) {
                p += 2;
                line++;
            }
        } while (col < n);
    }
    if (D_0017FAD2 & 2) {
        r->x = 0;
    }
    func_00179D18(r);
}
