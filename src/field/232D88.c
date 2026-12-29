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

extern u8 *gFieldWorkBuffer;
extern void MtxSinCos(s32, f32 *, f32 *);
typedef union { s32 i; f32 f; } S32Alias;

void DbgDrawCylinder(S232BD8Vec *center, s32 color, f32 radius, f32 height) {
    S232BD8 prim;
    S232BD8 spare;
    S232BD8Vec *top;
    S232BD8Vec *side;
    f32 s;
    f32 c;
    S232BD8Vec *ring;
    s32 *colors;
    s32 i;
    s32 angle;

    colors = (s32 *)gFieldWorkBuffer;
    ring = (S232BD8Vec *)((u8 *)colors + 0x80);
    top = (S232BD8Vec *)((u8 *)colors + 0xF8);
    side = (S232BD8Vec *)((u8 *)colors + 0x170);
    prim.verts = ring;
    prim.colors = colors;
    prim.unk8 = 0;
    angle = 0;
    for (i = 0; i < 9; i++) {
        MtxSinCos(angle, &s, &c);
        angle += 0x2000;
        ring[i].x = center->x + c * radius;
        ring[i].y = center->y;
        ring[i].z = center->z + s * radius;
        ((S32Alias *) colors)[i * 2].i = color;
        ((S32Alias *) colors)[i * 2 + 1].i = color;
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
    ((void (*)(S232BD8 *, s32, s32)) *(s32 *) njDrawLine3DSlot)(&prim, 8, 2);
    prim.verts = top;
    spare.type = 9;
    ((void (*)(S232BD8 *, s32, s32)) *(s32 *) njDrawLine3DSlot)(&prim, 8, 2);
    prim.verts = side;
    spare.type = 0x10;
    ((void (*)(S232BD8 *, s32, s32)) *(s32 *) njDrawLine3DSlot)(&prim, 8, 0);
}
