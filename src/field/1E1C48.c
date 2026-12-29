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

typedef struct Area {
    u8 pad0[6];
    s8 kind;
    u8 flags;
    u8 pad8[4];
    Model *parent;
    u8 pad10[4];
    f32 pos[3];
    u8 pad20[0xC];
    f32 offset[3];
    s32 turn[3];
    f32 scale[3];
    f32 radius;
    f32 size[3];
    f32 width;
    f32 height;
    u8 pad68[4];
    f32 rise;
} Area;

void VecCopyEvtArea(Vec4 *, f32 *);
void VecMulEvtArea(Vec4 *, Vec4 *, f32 *);
void VecAddEvtArea(Vec4 *, Vec4 *, Vec4 *);
void MtxTranslateVec(Vec4 *);
void MtxRotateVec(s32 *);
void MtxScaleV(f32 *);
void DbgDrawBox(void *, void *, u32);
void DbgDrawLine(Vec4 *, Vec4 *, u32);
void DbgDrawSphere(void *, u32, f32);
void DbgDrawCylinder(Vec4 *, u32, f32, f32);
void DbgDrawTriangle(Vec4 *, Vec4 *, Vec4 *, u32);

/* Draws one event area, for debugging. */
s32 EvtAreaDebugDraw(Area *o) {
    Vec4 a, b, c, d;
    Vec4 pos, offset, size;
    u32 color;
    Model *m;
    f32 s;

    color = (o->flags & 1) ? 0xFFC00000 : 0xFF0000C0;
    pos.x = 0;
    pos.y = 0;
    pos.z = 0;
    m = o->parent;
    if (m != 0) {
        pos.x = m->pos[0];
        pos.y = m->pos[1];
        pos.z = m->pos[2];
    }
    pos.x += o->pos[0];
    pos.y += o->pos[1];
    pos.z += o->pos[2];
    switch (o->kind) {
    case 0:
        if (o->flags & 4) {
            (*(void (**)(void))njPushMatrixExSlot)();
            VecCopyEvtArea(&offset, o->offset);
            MtxTranslateVec(&pos);
            MtxRotateVec(o->turn);
            if (o->flags & 8) {
                MtxScaleV(o->scale);
            }
            DbgDrawBox(o->offset, o->size, color);
            njPopMatrixEx();
        } else if (o->flags & 8) {
            size.x = o->size[0] * o->scale[0];
            size.y = o->size[1] * o->scale[0];
            size.z = o->size[2] * o->scale[0];
            DbgDrawBox(&pos, &size, color);
        } else {
            DbgDrawBox(&pos, o->size, color);
        }
        break;
    case 1:
        VecCopyEvtArea(&a, o->size);
        VecCopyEvtArea(&b, &o->width);
        if (o->flags & 8) {
            VecMulEvtArea(&a, &a, o->scale);
            VecAddEvtArea(&a, &a, &pos);
            VecMulEvtArea(&b, &b, o->scale);
            VecAddEvtArea(&b, &b, &pos);
        } else {
            VecAddEvtArea(&a, &a, &pos);
            VecAddEvtArea(&b, &b, &pos);
        }
        VecCopyEvtArea(&c, &a.x);
        VecCopyEvtArea(&d, &b.x);
        DbgDrawLine(&a, &b, color);
        c.y += o->rise;
        d.y += o->rise;
        DbgDrawTriangle(&a, &b, &c, color);
        DbgDrawTriangle(&b, &c, &d, color);
        break;
    case 2:
        a.x = o->size[0] + pos.x;
        a.y = o->size[1] + pos.y;
        a.z = o->size[2] + pos.z;
        if (o->flags & 8) {
            DbgDrawCylinder(&a, color, o->width * o->scale[0], o->height * o->scale[1]);
        } else {
            DbgDrawCylinder(&a, color, o->width, o->height);
        }
        break;
    case 3:
        if (o->flags & 4) {
            (*(void (**)(void))njPushMatrixExSlot)();
            VecCopyEvtArea(&offset, o->offset);
            MtxTranslateVec(&pos);
            MtxRotateVec(o->turn);
            if (o->flags & 8) {
                MtxScaleV(o->scale);
            }
            DbgDrawSphere(o->offset, color, o->radius);
            njPopMatrixEx();
        } else if (o->flags & 8) {
            s = o->scale[0];
            size.x = o->size[0] * s;
            size.y = o->size[1] * s;
            size.z = o->size[2] * s;
            DbgDrawSphere(&pos, color, o->radius * s);
        } else {
            DbgDrawBox(&pos, o->size, color);
        }
        break;
    }
    return 0;
}
