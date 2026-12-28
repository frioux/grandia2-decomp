#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 color;
    f32 pad[2];
} S23B6A8;

typedef struct {
    f32 x;
    f32 y;
    u8 pad8[8];
} S23B528;

typedef struct {
    f32 unk0;
    f32 unk4;
    u8 pad8[4];
    f32 unkC;
} S249860;

extern f32 D_0023B7C8[];
extern S23B6A8 D_0023B6A8[];
extern S23B528 D_0023B528[];
extern S249860 *D_00249860;
extern S249860 *D_00249864;

void func_0022D658(void) {
    u32 i;
    S23B6A8 *q;
    S23B6A8 *base;
    f32 w;

    base = D_0023B6A8;
    for (i = 0; i < 3; i++) {
        q = base;
        do {
//{
            q[0].y = q[2].y = D_0023B7C8[i];
            q[1].y = q[3].y = D_0023B7C8[i] + 32.0f;
//|
            q[0].y = q[2].y = D_0023B7C8[i];
            q[3].y = q[1].y = D_0023B7C8[i] + 32.0f;
//|
            q[2].y = q[0].y = D_0023B7C8[i];
            q[1].y = q[3].y = D_0023B7C8[i] + 32.0f;
//|
            q[2].y = q[0].y = D_0023B7C8[i];
            q[3].y = q[1].y = D_0023B7C8[i] + 32.0f;
//|
            q[2].y = D_0023B7C8[i];
            q[0].y = D_0023B7C8[i];
            q[3].y = D_0023B7C8[i] + 32.0f;
            q[1].y = D_0023B7C8[i] + 32.0f;
//}
            (*(void (**)(S23B6A8 *, s32, s32, s32))0x10061C)(q, 4, 0x64, 1);
            q += 4;
        } while (q < &base[12]);
    }
    w = D_00249860->unkC * D_00249860->unk4 * 2.2745099f + 30.0f;
    D_0023B528[7].x = w;
    D_0023B528[6].x = w;
    (*(void (**)(S23B528 *, s32, s32))0x1005E4)(&D_0023B528[4], 4, 1);
    w = D_00249860->unk0 * 0.0088502327f + 30.0f;
    D_0023B528[11].x = w;
    D_0023B528[10].x = w;
    (*(void (**)(S23B528 *, s32, s32))0x1005E4)(&D_0023B528[8], 4, 1);
    w = D_00249864->unkC * D_00249864->unk4 * 2.2745099f + 30.0f;
    D_0023B528[15].x = w;
    D_0023B528[14].x = w;
    (*(void (**)(S23B528 *, s32, s32))0x1005E4)(&D_0023B528[12], 4, 1);
}
