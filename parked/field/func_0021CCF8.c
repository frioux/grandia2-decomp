/* score 890 - near miss, registers or instruction order differ */
#include "common.h"
#include "slots.h"

typedef struct  {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 z;
    f32 radius;
} S21CCF8Bound;
typedef struct S21CCF8 {
    s32 unk0;
    s32 state;
    S21CCF8Bound *bound;
    u8 unkC[0xC];
    u8 unk18[0xC];
    u8 unk24[0xC];
    struct S21CCF8 *child;
    struct S21CCF8 *next;
} S21CCF8;
extern void FieldNodeTranslate(u8 *);
extern void FieldNodeRotate(u8 *);
extern void FieldNodeScale(u8 *);
extern void MtxTransformFull(f32 *, f32 *);
extern void func_0021CBD8(f32 *, f32 *, f32 *, f32);

void func_0021CCF8(S21CCF8 *node, f32 *center, f32 *radius) {
    f32 c[4];
    f32 p[4];
    f32 r;
    f32 one;
    f32 zero;
    s32 state;
    *radius = 0.0f;
    zero = *radius;
    r = zero;
    one = 1.0f;
    (*((void (**)(void)) njPushMatrixExSlot))();
    center[0] = zero;
    center[1] = zero;
    center[2] = zero;
    *radius = zero;
    do {
        njUnitMatrix(0);
        state = node->state;
        if (!(state & 1)) {
            FieldNodeTranslate(node->unkC);
        }
        if (!(state & 2)) {
            FieldNodeRotate(node->unk18);
        }
        if (!(state & 4)) {
            FieldNodeScale(node->unk24);
        }
        if (node->child != 0) {
            func_0021CCF8(node->child, c, &r);
            c[3] = one;
            MtxTransformFull(c, c);
            func_0021CBD8(center, radius, c, r);
        }
        if (node->bound != 0) {
            p[0] = node->bound->x;
            p[1] = node->bound->y;
            p[2] = node->bound->z;
            p[3] = one;
            MtxTransformFull(p, p);
            func_0021CBD8(center, radius, p, node->bound->radius);
        } else {
            p[0] = 0.0f;
            p[1] = 0.0f;
            p[2] = 0.0f;
            do {
            }
            while (0);
            p[3] = one;
            func_0021CBD8(center, radius, p, p[0]);
        }
        node = node->next;
    }
    while (node != 0);
    njPopMatrixEx();
}
