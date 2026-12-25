#include "common.h"

/* PARKED at score 80: a2/a3/t1 the other way round. */

typedef struct {
    u8 pad0[0x68];
    s8 element;
    u8 pad69[3];
} Member;

extern s32 D_002372C0[];
extern s32 D_002373A0[];
extern Member *D_0023A360;
extern u16 D_002397EC;
extern u8 *D_0023A358;
extern s32 D_00238790;
extern s32 D_002397D8;

void func_0019FA00(s32 file, void *slot, s32 offset, s32 size);
void func_001A5888(s32 kind);

void func_001AC880(void) {
    s32 who = D_002372C0[36];
    Member *m = &D_0023A360[D_002373A0[who - 1]];
    u16 mode = D_002397EC;
    u8 *save = D_0023A358;
    s32 element = D_002372C0[38];
    switch (mode) {
    case 0x6000:
        func_0019FA00(D_00238790, &D_002397D8, 0, 0x80);
        if (who == 0) {
            func_001A5888(9);
        } else {
            func_001A5888(8);
        }
        break;
    case 0x6100:
        func_001A5888(m->element);
        break;
    case 0x6110:
        element = m->element & 0xF;
        func_001A5888(element);
        break;
    case 0x6200:
        element = save[0x23] & 0xF;
        func_001A5888(element);
        break;
    }
    D_002372C0[38] = element;
}
