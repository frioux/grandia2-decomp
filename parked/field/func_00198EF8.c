#include "common.h"
#include "field_msg.h"

extern u8 D_00236DFB;  /* window state the script waits on */
extern u8 D_00236E09;  /* kind of the open box */
extern u8 D_00236E0A;  /* forced box */
extern u8 *D_00236E24; /* command or character being read */
extern u8 D_00236E8E;  /* fast-forwarding */
extern u16 D_00236E96; /* frames per character */
extern u8 D_00236E9A;

void func_00192D30(u8 kind, u8 *left, u8 *top, u8 *right, u8 *bottom, u8 face,
                   u16 name, u8 *out);
void func_00194148(u8 left, u8 top, u8 right, u8 bottom, u8 *text);

/* PARKED (78%, same size 472): only register allocation differs. The disc keeps
 * the script pointer `p` in $t2 (here $v1) and the 0x17 constant / loop byte
 * move accordingly; the first three stores also use $a0/$a2 swapped. */
/* Skips to the zero-terminated end of the page's 0x17 sequence. */
s32 func_00198EF8(void) {
    u8 rect[5];
    u8 *p;
    u8 c;

    D_00236E96 = 1;
    D_00236E8E = 0;
    D_00236E9A = 0;
    gWin.flags &= 0xF3FF;
    if (gWin.flags & WIN_CHOICE) {
        gWin.choiceText = D_00236E24;
        D_00236E24--;
        c = *D_00236E24++;
        D_00236DFB = 0;
        gWin.choiceCount = c >> 5;
        gWin.rect[0] = rect[0];
        gWin.rect[1] = rect[1];
        func_00194148(rect[0], rect[1], rect[2], rect[3], D_00236E24);
        p = D_00236E24;
        while (*p++ != 0x17 || *p++ != 0) {
        }
        D_00236E24 = p;
    } else {
        if (D_00236E0A == 0) {
            func_00192D30(D_00236E09 - 1, &rect[0], &rect[1], &rect[2], &rect[3], 0, 0, &rect[4]);
        } else {
            p = D_00236E24;
            func_00192D30(D_00236E0A, &rect[0], &rect[1], &rect[2], &rect[3],
                          p[1] >> 5, p[0] | ((p[1] & 0x1F) << 8), &rect[4]);
        }
        func_00194148(rect[0], rect[1], rect[2], rect[3], D_00236E24);
        p = D_00236E24;
        D_00236DFB = 0;
        while (*p++ != 0x17 || *p != 0) {
        }
        D_00236E24 = p + 1;
        gWin.flags &= 0xF4DF;
    }
    return 1;
}
