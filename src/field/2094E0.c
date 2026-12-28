#include "common.h"

typedef struct  {
    s32 count0;
    s32 count1;
    s32 count2;
    s32 count3;
    s32 count4;
    s32 count5;
    u8 *data18;
    u8 *data1C;
    u8 *data20;
    u8 *data24;
    u8 *data28;
    u8 *data2C;
    u8 *data30;
    u8 *data34;
    u8 *data38;
    u8 *data3C;
    u8 *data40;
    u8 *data44;
} S23A878;
extern S23A878 *D_0023A878;

static inline u32 Align32(u32 n) {
    return (n & 0x1F) ? (n & ~0x1F) + 0x20 : n;
}

u32 *func_002094E0(u32 *p) {
    S23A878 *a = D_0023A878;
    u32 n;

    *p = 0;
    a->data18 = (u8 *) p;
    n = a->count0 * 0x1C + 4;
    p += Align32(n) >> 2;
    *p = 0;
    a->data1C = (u8 *) p;
    n = (a->count1 << 7) + 4;
    p += Align32(n) >> 2;
    *p = 0;
    a->data20 = (u8 *) p;
    n = a->count2 * 0x44 + 4;
    p += Align32(n) >> 2;
    a->data24 = (u8 *) p;
    a->data28 = (u8 *) p;
    n = a->count3 * 4;
    p += Align32(n) >> 2;
    a->data2C = (u8 *) p;
    a->data30 = (u8 *) p;
    a->data34 = (u8 *) p;
    n = a->count4 * 0x10;
    p += Align32(n) >> 2;
    D_0023A878->data38 = (u8 *) p;
    a->data3C = (u8 *) p;
    a->data40 = (u8 *) p;
    n = a->count5 * 0xC;
    p += Align32(n) >> 2;
    a->data44 = (u8 *) p;
    return p;
}
