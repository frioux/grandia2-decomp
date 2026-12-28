#include "common.h"

void func_00289A08(s32, s32, s32, s32, s32 *, s32 *, s32 *);
s32 func_002896D0(s32, s32, s32, s32, s32 *, s32 *, s32 *);
void func_00288C98(s32, s32);

typedef struct {
    s32 f0;
    s32 f4;
    s32 a8[4];
    s32 a18[4];
    u8 pad28[0x128 - 0x28];
    u8 *f128;
    s32 count;
    s32 f130;
    s32 f134;
    s32 f138;
    s32 f13C;
} Slot;
typedef struct {
    Slot e[2];
    s32 cur;
} SlotTable;
typedef struct {
    u8 *f0;
    u8 pad4[0xC];
    s32 f10;
} Frame;
extern s32 D_003F8B94;
extern s32 D_003F8CC8;
extern s32 D_003F8CE8;
extern s32 D_003F8D6C;
extern Frame *D_003F8E04;
extern Frame *D_003F8E08;
extern Frame *D_003F8E0C;
extern SlotTable D_003F91B8;
extern u8 D_003FFF60[];
s32 func_002896D0(s32 MBA, s32 dct, s32 mbType, s32 motionType, s32 *pmv, s32 *mvfs, s32 *dmvector) {
    s32 x;
    s32 y;
    s32 bx;
    s32 by;
    s32 id;
    s32 intra;
    s32 i;
    s32 n;
    u64 *p;
    Frame *f;

    x = MBA % D_003F8CE8;
    y = MBA / D_003F8CE8;
    bx = x * 16;
    by = y * 16;
    intra = mbType & 1;
    if (intra) {
        while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
        }
        D_003F91B8.e[D_003F91B8.cur].f138 = 0;
    } else {
        if ((u32)(motionType - 1) >= 3) {
            func_00288C98((s32)D_003FFF60, motionType);
            D_003F8CC8 = 1;
            return 0;
        }
        func_00289A08(bx, by, mbType, motionType, pmv, mvfs, dmvector);
        while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
        }
        n = D_003F91B8.e[D_003F91B8.cur].count;
        p = (u64 *)((D_003F8B94 & 0x0FFFFFFF) | 0x20000000);
        for (i = 0; i < n; i++) {
            id = (i == n - 1) ? 0 : 3;
            p[0] = ((u64)(D_003F91B8.e[D_003F91B8.cur].a8[i] & 0x0FFFFFFF) << 32) | 0x30000030;
            p[2] = ((u64)(D_003F91B8.e[D_003F91B8.cur].a18[i] & 0x0FFFFFFF) << 32) | ((u64)id << 28) | 0x30;
            p += 4;
        }
        __asm__ volatile("sync");
        *(volatile u32 *)0x1000D480 = D_003F91B8.e[D_003F91B8.cur].f0;
        *(volatile u32 *)0x1000D430 = D_003F8B94;
        *(volatile u32 *)0x1000D420 = 0;
        *(volatile u32 *)0x1000D400 = 0x105;
        D_003F91B8.e[D_003F91B8.cur].f138 = 1;
    }
    if (dct == 1 && (mbType & 2)) {
        D_003F91B8.e[D_003F91B8.cur].f134 = dct;
    } else {
        D_003F91B8.e[D_003F91B8.cur].f134 = 0;
    }
    D_003F91B8.e[D_003F91B8.cur].f130 = intra;
    if (D_003F8D6C == 3) {
        D_003F91B8.e[D_003F91B8.cur].f128 = D_003F8E04->f0 + (x * D_003F8E04->f10 + y) * 0x180;
    } else {
        f = (D_003F8D6C == 2) ? D_003F8E0C : D_003F8E08;
        D_003F91B8.e[D_003F91B8.cur].f128 = f->f0 + (x * f->f10 + y) * 0x180;
    }
    return 1;
}
