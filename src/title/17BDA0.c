#include "common.h"

extern s32 D_0018C850[];
extern u8 D_00187C50[];
extern void func_0017EB20(s32 a, void *b, s32 c, s32 d);
extern s32 D_00187C78;
extern s32 D_00187B64;
extern s32 D_0018C7E0[];
extern void func_0017E998(s32 a, void *b, s32 c, s32 d);

void func_0017BDA0(s32 i) {
    func_0017EB20(D_0018C850[i], D_00187C50, 0xE, 0x80);
}

void func_0017BDC8(s32 skip) {
    s32 x = D_00187C78;
    s32 unused[8];

    if (skip == 0) {
        D_00187B64 = 0xE800;
        func_0017EB20(D_0018C7E0[8], D_00187C50, 0xC, 0x80);
        func_0017EB20(D_0018C7E0[2], D_00187C50, 0x10, 0x40);
        func_0017EB20(D_0018C7E0[1], D_00187C50, 0xD, 0x80);
        func_0017EB20(D_0018C7E0[19], D_00187C50, 0x11, 0x40);
        func_0017EB20(D_0018C7E0[0], D_00187C50, 0x12, 0x100);
        func_0017E998(D_0018C7E0[11], D_00187C50, 0x13, 0x100);
        func_0017EB20(D_0018C7E0[9], D_00187C50, 0xA, 0x200);
        func_0017BDA0(x);
        NO_TAIL_CALL();
    }
}
