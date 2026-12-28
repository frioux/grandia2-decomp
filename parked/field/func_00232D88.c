/* score 2075 - 3 instructions fewer than the disc, so the shape of the code differs */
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

extern u8 *D_0023A3D4;
extern void func_002147A0(s32, f32 *, f32 *);

void func_00232D88(S232BD8Vec *center, s32 color, f32 radius, f32 height) {
    S232BD8 prim;
    S232BD8Vec *top;
    S232BD8Vec *side;
    f32 s;
    f32 c;
    S232BD8Vec *ring;
    s32 *colors;
    s32 i;

    colors = (s32 *)D_0023A3D4;
    ring = (S232BD8Vec *)((u8 *)colors + 0x80);
    top = (S232BD8Vec *)((u8 *)colors + 0xF8);
    side = (S232BD8Vec *)((u8 *)colors + 0x170);
    prim.verts = ring;
    prim.colors = colors;
    prim.unk8 = 0;
    for (i = 0; i < 9; i++) {
        func_002147A0(i * 0x2000, &s, &c);
        ring[i].x = center->x + c * radius;
        ring[i].y = center->y;
        ring[i].z = center->z + s * radius;
        colors[i * 2] = color;
        colors[i * 2 + 1] = color;
        top[i].x = ring[i].x;
        top[i].y = ring[i].y + height;
        top[i].z = ring[i].z;
        side[i * 2].x = ring[i].x;
        side[i * 2 + 1].x = top[i].x;
        side[i * 2].y = ring[i].y;
        side[i * 2 + 1].y = top[i].y;
        side[i * 2].z = ring[i].z;
        side[i * 2 + 1].z = top[i].z;
    }
    prim.type = 9;
    (*(void (**)(S232BD8 *, s32, s32))njDrawLine3DSlot)(&prim, 8, 2);
    prim.verts = top;
    prim.type = 9;
    (*(void (**)(S232BD8 *, s32, s32))njDrawLine3DSlot)(&prim, 8, 2);
    prim.verts = side;
    prim.type = 0x10;
    (*(void (**)(S232BD8 *, s32, s32))njDrawLine3DSlot)(&prim, 8, 0);
}
