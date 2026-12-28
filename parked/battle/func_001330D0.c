/* Parked: score 105. */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct  {
    s32 unk0;
    u8 pad4[0xC];
} Unk16F670Slot;
typedef struct  {
    s32 id;
    s32 value;
    s32 unk8;
    s32 unkC;
    f32 x;
    f32 y;
    f32 z;
    u8 pad1C[4];
    f32 unk20[5];
    Unk16F670Slot slots[8];
} Unk16F670;
typedef struct  {
    f32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    f32 unk14;
} Unk165DD0;
typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Unk16F940;
extern Unk16F670 D_0016F670[];
extern s32 D_00165DE8[];
//{
extern volatile Unk165DD0 D_00165DD0;
//|
extern Unk165DD0 D_00165DD0;
//}
//{
extern volatile Unk16F940 D_0016F940;
//|
extern Unk16F940 D_0016F940;
//}
extern s32 D_0016F668;
extern void func_00136438(void);

void func_001330D0(void) {
    s32 i;
    Unk16F670 *e;
    D_0016F668 = 0x100E;
    func_00136438();
    e = D_0016F670;
    for (i = 0; i < 4; i++) {
        e->id = 1;
        e->value = 1;
        e->x = (i * 160.0f) + 8.0f;
        e->y = -80.0f;
        e->unk20[0] = (e->unk20[1] = 0.0f);
        e->unk20[4] = 0.0f;
        e->unk20[3] = 0.0f;
        e->unk20[2] = 0.0f;
        e->slots[7].unk0 = 0;
        e->slots[6].unk0 = 0;
        e->slots[5].unk0 = 0;
        e->slots[4].unk0 = 0;
        e->slots[3].unk0 = 0;
        e->slots[2].unk0 = 0;
        e->slots[1].unk0 = 0;
        e->slots[0].unk0 = 0;
        e->unkC = 0;
        D_00165DE8[i] = 0;
        e++;
    }
//P
    D_00165DD0.unk14 = 128.0f;
    D_00165DD0.unk4 = 4;
    D_0016F940.unk0 = 0;
    D_00165DD0.unk0 = 0.0f;
    D_0016F940.unk4 = 0;
    D_00165DD0.unk8 = 0;
    D_00165DD0.unkC = 0;
    D_00165DD0.unk10 = 0;
//E
}
