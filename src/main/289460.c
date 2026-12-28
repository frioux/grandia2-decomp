#include "common.h"

extern s32 D_003F8CE0;
extern s32 D_003F8CE4;
extern s32 D_003F8CF8;
extern s32 D_003F8CFC;
extern s32 D_003F8D04;
extern s32 D_003F8D08;
extern s32 D_003F8D0C;
extern s32 D_003F8D10;
extern s32 D_003F8D14;
extern s32 D_003F8D18;
extern s32 D_003F9470;

u32 func_0028CC38(s32);
void func_00288CC8(s32);
void func_0028B438(s32);
void func_00289460(void);
extern char D_003FFE60[];
extern char D_003FFE88[];
void func_00289460(void) {
    u32 v;
    u32 a;
    u32 b;
    u32 c;
    u32 d;

    D_003F9470 = 1;
    func_0028B438(0);
    v = func_0028CC38(0x1C);
    a = (v >> 1) & 0xFFF;
    b = (v >> 13) & 3;
    c = (v >> 15) & 3;
    D_003F8D0C = (v >> 17) & 3;
    if (D_003F8D0C != 1) {
        func_00288CC8(D_003FFE60);
    }
    D_003F8D08 = (v >> 19) & 1;
    D_003F8D04 = v >> 20;
    v = func_0028CC38(0x10);
    D_003F8D18 = v & 0x1F;
    D_003F8D14 = (v >> 5) & 3;
    D_003F8D10 = (v >> 7) & 1;
    d = v >> 8;
    if (D_003F8D04 != 0x48 && D_003F8D04 != 0x58) {
        func_00288CC8(D_003FFE88);
    }
    D_003F8CE0 = (c << 12) | (D_003F8CE0 & 0xFFF);
    D_003F8CE4 = (b << 12) | (D_003F8CE4 & 0xFFF);
    D_003F8CF8 += a << 18;
    D_003F8CFC += d << 10;
}
