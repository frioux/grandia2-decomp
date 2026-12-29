#include "common.h"
#include "slots.h"

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

typedef struct Model {
    u8 pad0[8];
    f32 pos[3];
} Model;

typedef struct Box {
    u8 pad0[7];
    u8 flags;
    u8 pad8[4];
    Model *parent;
    u8 pad10[4];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0xC];
    f32 offset[3];
    s32 rx;
    s32 ry;
    s32 rz;
    f32 size[3];
    u8 pad50[4];
    f32 scale[3];
} Box;

extern Vec4 D_00238DF8[];
extern Vec4 D_00246E78[];

void FieldMatrixTranslate(f32 *);
void FieldMatrixRotate(s32, s32, s32);
void MtxTransScale(f32, f32, f32);
void MtxTransformFull(Vec4 *, Vec4 *);
void func_001DCDF8(Box *, s32, s32, s32);

static inline void Scale(f32 *size, f32 x, f32 y, f32 z) {
    MtxTransScale(size[0] * x, size[1] * y, size[2] * z);
}

/* Adds the twelve triangles of a box's sides. */
void func_001DCF30(Box *o) {
    Vec4 pos;
    s8 flags;
    f32 x, y, z;
    Model *m;
    Vec4 *src, *dst;

    flags = o->flags;
    (*(void (**)(void))njPushMatrixExSlot)();
    m = o->parent;
    x = o->x;
    y = o->y;
    z = o->z;
    if (m != 0) {
        x += m->pos[0];
        y += m->pos[1];
        z += m->pos[2];
    }
    pos.x = x;
    pos.y = y;
    pos.z = z;
    njUnitMatrix(0);
    FieldMatrixTranslate(&pos.x);
    if (flags & 4) {
        FieldMatrixRotate(o->rx, o->ry, o->rz);
        FieldMatrixTranslate(o->offset);
    }
    {
        f32 sx = o->scale[0];
        f32 sy = o->scale[1];
        f32 sz = o->scale[2];

        MtxTransScale(o->size[0] * sx, o->size[1] * sy, o->size[2] * sz);
    }
    src = D_00238DF8;
    dst = D_00246E78;
    MtxTransformFull(src, dst);
    MtxTransformFull(++src, ++dst);
    MtxTransformFull(++src, ++dst);
    MtxTransformFull(++src, ++dst);
    MtxTransformFull(++src, ++dst);
    MtxTransformFull(++src, ++dst);
    MtxTransformFull(++src, ++dst);
    MtxTransformFull(src + 1, dst + 1);
    func_001DCDF8(o, 0, 1, 2);
    func_001DCDF8(o, 3, 2, 1);
    func_001DCDF8(o, 4, 5, 0);
    func_001DCDF8(o, 1, 0, 5);
    func_001DCDF8(o, 0, 2, 4);
    func_001DCDF8(o, 6, 4, 2);
    func_001DCDF8(o, 1, 5, 3);
    func_001DCDF8(o, 7, 3, 5);
    func_001DCDF8(o, 2, 3, 6);
    func_001DCDF8(o, 7, 6, 3);
    func_001DCDF8(o, 6, 7, 4);
    func_001DCDF8(o, 5, 4, 7);
    njPopMatrixEx();
}
