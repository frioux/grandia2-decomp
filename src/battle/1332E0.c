#include "common.h"

extern s32 D_00165DDC;

typedef struct {
    u8 unk0[0x58];
    s32 next;
    u8 unk5C[0x18];
    s32 unk74;
    u8 unk78[0x254 - 0x78];
} Actor;
typedef struct {
    s32 unk0;
    s32 index;
    s32 unk8;
} Current;
extern Actor D_00161B18[];
extern Current D_00165DD0;
extern s32 func_0010CD10();

void IpGaugeSetShown(s32 arg0) {
    if (arg0 == 0) {
        D_00165DDC = 0;
        return;
    }
    D_00165DDC = 1;
}

void func_00133300(s32 arg0) {
    *(f32 *)((u8 *)(&D_00165DD0) + 0) = 1.0f;
    *(s32 *)((u8 *)(&D_00165DD0) + 4) = arg0;
}

void func_00133320(void) {
    s32 n = D_00161B18[D_00165DD0.index].next;

    if (n >= 4 && (&D_00161B18[n])->unk74 <= 4) {
        D_00165DD0.unk8 = func_0010CD10(&D_00161B18[n]);
    }
}
