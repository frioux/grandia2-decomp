/* score 569 - the disc keeps the angle step 0x2000 in a saved register */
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

extern s32 *gFieldWorkBuffer;
extern void MtxSinCos(s32, f32 *, f32 *);
typedef union { s32 i; f32 f; } S32Alias;

void DbgDrawSphere(S232BD8Vec *center, s32 color, f32 radius) {
    S232BD8 prim;
    f32 s;
    f32 c;
    S232BD8Vec *verts;
    s32 *colors;
    s32 i;
    s32 angle;

    colors = gFieldWorkBuffer;
    verts = (S232BD8Vec *)(colors + 0x10);
    prim.verts = verts;
    prim.colors = colors;
    prim.unk8 = 0;
    angle = 0;
    for (i = 0; i < 9; i++) {
        MtxSinCos(angle, &s, &c);
        verts[i].x = center->x + c * radius;
        verts[i].y = center->y;
        verts[i].z = center->z + s * radius;
        ((S32Alias *) colors)[i].i = color;
        angle += 0x2000;
    }
    prim.type = 9;
    ((void (*)(S232BD8 *, s32, s32)) *(s32 *) njDrawLine3DSlot)(&prim, 8, 2);
}
