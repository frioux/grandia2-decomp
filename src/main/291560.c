#include "common.h"
/* G: 8 */

typedef struct {
    u64 lo, hi;
} Q;

Q *func_00291560(Q *p) {
    p->lo = 0x1000000000008000;
    p->hi = 0xE;
    return p + 1;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} S;
extern S D_003F9F20;
extern s32 D_00401A80;
extern s32 D_00401A84;
extern s32 D_00401A88;
extern s32 D_00401A8C;
extern s32 D_00401A90;
extern void func_00291330(void);
extern void func_00291418(u8 *);
extern void func_002913E8(s16, s16);

s32 func_00291580(u8 *p) {
    func_00291418(p);
    D_00401A80 = (s32)p;
    if (D_003F9F20.unk6 != 0) {
        func_002913E8(D_003F9F20.unk0, D_003F9F20.unk2);
    }
    D_00401A80 = (s32)func_00291560((Q *)D_00401A80);
    return (D_00401A80 - (s32)p) >> 4;
}

void func_002915D8(s32 a, s32 b, s32 c, s32 d) {
    D_003F9F20.unk0 = 0;
    D_003F9F20.unk6 = 1;
    D_003F9F20.unk2 = 0;
    D_003F9F20.unk4 = 0;
    D_003F9F20.unkA = 0;
    D_003F9F20.unkC = 0;
    D_00401A84 = c;
    D_00401A88 = d;
    func_00291330();
    D_00401A8C = a;
    D_00401A90 = b;
}
