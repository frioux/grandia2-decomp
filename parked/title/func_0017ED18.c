/* Parked: score 120. The character's high byte is copied without a mask. Written like
 * func_0017EF48 (code = p[1]; hi = p[0]; code = hi | (code << 8)) the top of the loop is right,
 * but the loop is then a few instructions too short for the loop pass, which moves the address
 * of D_00187C68 out of it (score 335); p[zero] is only a way of making it longer. */
#include "common.h"

typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 w;
    s32 h;
    s32 x;
    s32 y;
    s32 row;
    u8 *text;
} Text17ED18;
extern u16 D_00187B76;
extern u8 D_00187C68;
extern s32 titleTextWork;
extern s32 D_0018BA94;
extern u8 func_0017E5B8(u16);
extern void func_0017E8A0(Text17ED18 *);
extern void func_0017F1C0(s32, s32, s32);
extern void func_0017F220(s32, s32, s32, s32);

void func_0017ED18(Text17ED18 *r, s32 n) {
    s32 line = 0;
    s32 col = 0;
    u8 *p = r->text;
    u16 code;
    s32 zero;
    u64 hi;

    if (D_00187B76 & 2) {
        func_0017F1C0(D_0018BA94, 0, r->row * 0x30);
    } else {
        func_0017F1C0(titleTextWork, 0, r->row * 0x30);
    }
    if (p == NULL) {
        func_0017E8A0(r);
        return;
    }
    while ((p[0] == 0x20) && (p[1] < 0xF0)) {
        p++;
        if ((--n) <= 0) {
            break;
        }
    }
    if (n > 0) {
        zero = 0;
        do {
            hi = p[1];
            if (hi >= 0xF0) {
                code = hi;
                code = p[zero] + (code << 8);
                p += 2;
            } else
                if (p[zero] >= 0x20) {
                code = *(p++);
            } else {
                break;
            }
            if (D_00187B76 & 2) {
                func_0017F220(code, r->row, (col * 0xC) + r->x, zero);
            } else {
                func_0017F220(code, r->row, (col + line) * 0xC, zero);
            }
            D_00187C68 = func_0017E5B8(code);
            if (!D_00187C68) {
                col += 2;
            } else {
                col++;
            }
            if ((p[zero] == 0xD) && (p[1] == 7)) {
                p += 2;
                line++;
            }
        }
        while (col < n);
    }
    if (D_00187B76 & 2) {
        r->x = zero;
    }
    func_0017E8A0(r);
}
