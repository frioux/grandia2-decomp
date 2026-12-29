/* score 35 - near miss, registers or instruction order differ */
#include "common.h"
#include "slots.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    s32 color;
    f32 pad[2];
} S23B6A8;
typedef struct  {
    f32 x;
    f32 y;
    u8 pad8[8];
} S23B528;
typedef struct  {
    f32 unk0;
    f32 unk4;
    u8 pad8[4];
    f32 unkC;
} S249860;
extern f32 D_0023B7C8[];
extern S23B6A8 D_0023B6A8[];
extern S23B528 gFieldBarSlideVerts[];
extern S249860 *gMiniGamePlayer;
extern S249860 *gMiniGameRival;

void func_0022D658(void) {
    f32 *new_var;
    u32 i;
    S23B6A8 *q;
    S23B6A8 *base;
    int new_var2;
    f32 w;
    new_var2 = 0;
    base = D_0023B6A8;
    for (i = new_var2; i < 3; i++) {
        new_var = &D_0023B7C8[i];
        q = base;
        do {
            q[0].y = (q[2].y = *new_var);
            q[3].y = (q[1].y = (*new_var) + 32.0f);
            (*((void (**)(S23B6A8 *, s32, s32, s32)) njDrawTextureSlot))(q, 4, 0x64, 1);
            q += 4;
        }
        while (q < (&base[12]));
    }
    w = gMiniGamePlayer->unk4;
    w = w * gMiniGamePlayer->unkC;
    ;
    gFieldBarSlideVerts[6].x = (w * 2.2745099f) + 30.0f;
    gFieldBarSlideVerts[7].x = (w * 2.2745099f) + 30.0f;
    (*((void (**)(S23B528 *, s32, s32)) njDrawPolygonSlot))(&gFieldBarSlideVerts[4], 4, 1);
    w = (gFieldBarSlideVerts[10].x = (gMiniGamePlayer->unk0 * 0.0088502327f) + 30.0f);
    gFieldBarSlideVerts[11].x = w;
    (*((void (**)(S23B528 *, s32, s32)) njDrawPolygonSlot))(&gFieldBarSlideVerts[8], 4, 1);
    w = ((gMiniGameRival->unk4 * gMiniGameRival->unkC) * 2.2745099f) + 30.0f;
    gFieldBarSlideVerts[14].x = w;
    gFieldBarSlideVerts[15].x = w;
    (*((void (**)(S23B528 *, s32, s32)) njDrawPolygonSlot))(&gFieldBarSlideVerts[12], 4, 1);
}
