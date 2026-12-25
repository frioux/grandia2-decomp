#include "common.h"

void func_00251C28(u8 *base, s32 column, s32 row, s16 value) {
    *(s16 *)(base + (row << 11) + (column << 1)) = value;
}

typedef struct {
    s32 unk0, unk4;
} W;
typedef struct {
    s32 v[7];
} R;
extern W *D_002E4F54;
extern s32 D_002E4FD0;
extern u8 D_002E4F40[];
extern void func_00251AA0(s32, u32, s32);
extern void func_00251AD0(s32, s32, s16, s16, s16);
extern void func_0025D238(u8 *);
extern void njReLoadRectangleTexturePartNum(s32, s32, s32, R *);

void func_00251C40(u8 *s, s32 x, s32 y) {
    s32 i = 0;
    R r;

    D_002E4F54->unk4 = 4;
    func_00251AA0(D_002E4FD0, 0x80008000, 0x40000);
    while (*s != 0) {
        s32 c = *s++ << 8;

        c += *s++;
                func_00251AD0(D_002E4F54->unk0, D_002E4F54->unk4, (s16)c, x + i * 0x18, y);
        i++;
    }
    r.v[3] = y;
    r.v[1] = 0x18;
    r.v[5] = y;
    r.v[0] = 0x400;
    r.v[6] = 0x400;
    r.v[2] = 0;
    r.v[4] = 0;
    func_0025D238(D_002E4F40);
    njReLoadRectangleTexturePartNum(0, D_002E4FD0, 0x40000000, &r);
}
