/* score 120. A move and a jump delay slot are swapped. */
#include "common.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

typedef struct Tri {
    s32 kind;
    Vec3 p0;
    Vec3 e1;
    Vec3 e2;
    Vec3 n;
    u8 pad34[0xC];
} Tri;

typedef struct TriList {
    s32 count;
    Tri items[1];
} TriList;

extern TriList *D_00238EE8;

void func_00232C68(void *, u32, f32);
void func_00232F68(Vec3 *, Vec4 *, Vec4 *, u32);

/* Debug drawing of the listed triangles and three lines. */
void func_001DD3D0(void *a, void *b, void *c, f32 la, f32 lb) {
    s32 i;
    s32 n = D_00238EE8->count;

    for (i = 0; i < n; i++) {
        Tri *t = &D_00238EE8->items[i];
        Vec4 u, v;

        u.x = t->p0.x + t->e1.x;
        u.y = t->p0.y + t->e1.y;
        u.z = t->p0.z + t->e1.z;
        v.x = t->p0.x + t->e2.x;
        v.y = t->p0.y + t->e2.y;
        v.z = t->p0.z + t->e2.z;
        func_00232F68(&t->p0, &u, &v, 0xFF606060);
    }
    func_00232C68(a, 0xFFC00000, la);
    func_00232C68(b, 0xFF00C0C0, lb);
    func_00232C68(c, 0xFF0000C0, lb);
}
