/* score 1634 - 6 instructions fewer than the disc, so the shape of the code differs */
#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S232BD8Vec;

typedef struct {
    S232BD8Vec *verts;
    s32 *colors;
    s32 unk8;
    s32 type;
} S232BD8;

extern s32 *D_0023A3D4;
extern void func_002147A0(s32, f32 *, f32 *);

void func_00232C68(S232BD8Vec *center, s32 color, f32 radius) {
    S232BD8 prim;
    f32 s;
    f32 c;
    S232BD8Vec *verts;
    s32 *colors;
    s32 i;

    colors = D_0023A3D4;
    verts = (S232BD8Vec *)(colors + 0x10);
    prim.verts = verts;
    prim.colors = colors;
    prim.unk8 = 0;
    for (i = 0; i < 9; i++) {
        func_002147A0(i * 0x2000, &s, &c);
        verts[i].x = center->x + c * radius;
        verts[i].y = center->y;
        verts[i].z = center->z + s * radius;
        colors[i] = color;
    }
    prim.type = 9;
    (*(void (**)(S232BD8 *, s32, s32))njDrawLine3DSlot)(&prim, 8, 2);
}
