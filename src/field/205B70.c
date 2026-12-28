#include "common.h"

extern char D_00244A20[];

/* whether either of the two names differs from the game's */
s32 func_00205B70(u8 *data) {
    u8 *second = data + 0xE74;
    char *name = D_00244A20;
    s32 differs = 0;
    u32 i;

    for (i = 0; i < 0xE; i++) {
        if (data[i] ^ *name) {
            differs = 1;
        }
        if (second[i] ^ *name) {
            differs = 1;
        }
        name++;
    }
    return differs;
}

typedef struct  {
    void *pos;
    s32 unk4;
    s32 width;
    s32 height;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    void *unk1C;
} S205BD0;
extern u8 *D_0023A390;
extern u8 D_002397D8[];
extern s32 D_002386C0[];
extern s32 D_00238708;
extern s32 D_00238738;
extern s32 D_0023873C;
extern s32 D_00238740;
extern s32 D_00238744;
extern s32 D_00238748;
extern s32 D_0023874C;
extern s32 D_00238750;
extern s32 D_00238754;
extern s32 D_00238758;
extern s32 D_00238760;
extern s32 func_002049D0(s32);
extern void func_0019FA00(s32, void *, s32, s32);
extern void func_0019FE38(S205BD0 *, s32);

void func_00205BD0(s32 id, s32 slot) {
    S205BD0 r;
    s32 page = slot & 0xF;
    u8 *name = D_0023A390;
    name += id * 60;
    r.pos = D_002397D8;
    r.unk4 = page;
    r.width = 0x200;
    r.height = 0x18;
    r.unk10 = 0;
    r.unk14 = 0;
    r.unk18 = 0x200;
    switch (id & 0xF000) {
        case 0x1000:
            func_002049D0(D_00238738);
            break;
        case 0x2000:
            func_002049D0(D_0023873C);
            break;
        case 0x3000:
            func_0019FA00(D_00238740, D_002397D8, page, 0x200);
            break;
        case 0x4000:
            func_0019FA00(D_00238744, D_002397D8, page, 0x200);
            break;
        case 0x5000:
            func_0019FA00(D_00238748, D_002397D8, page, 0x200);
            break;
        case 0x6000:
            func_002049D0(D_0023874C);
            func_0019FA00(D_00238708, D_002397D8, 0xB, 0x80);
            break;
        case 0x7000:
            func_002049D0(D_00238750);
            func_0019FA00(D_00238708, D_002397D8, 0xB, 0x80);
            break;
        case 0x8000:
            func_002049D0(D_00238754);
            break;
        case 0x9000:
            func_0019FA00(D_00238758, D_002397D8, page, 0x200);
            func_0019FA00(D_00238708, D_002397D8, 0xB, 0x80);
            break;
        case 0xA000:
            func_002049D0(D_00238760);
            func_0019FA00(D_00238708, D_002397D8, 0xB, 0x80);
            break;
        case 0xB000:
            func_002049D0(D_002386C0[14]);
            func_0019FA00(D_002386C0[18], D_002397D8, 0xB, 0x80);
            break;
        default:
            r.width = 0x1B0;
            r.unk1C = name + 0xC;
            func_0019FE38(&r, 0x20);
            break;
    }
}
