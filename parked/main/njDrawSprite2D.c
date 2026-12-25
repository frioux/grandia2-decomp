/* 625: attr stays in a2 on the disc and is shifted as 64 bits (dsrl); compare func_00258C10. */
#include "common.h"

typedef struct {
    u8 pad[0x10];
    s16 tex;
    u8 pad12[2];
} S;
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 tex;
} T;
typedef struct {
    s32 unk0[6];
    T **list;
    S *items;
} A;
typedef struct {
    A *a;
    f32 z;
    u32 attr;
} P;
extern void func_002A6A80(const char *, ...);
extern void __th_PolygonEntry(s32, s32, P *, s32, s32);
extern char D_003FC3E8[];

void njDrawSprite2D(A *a, s32 i, u32 attr, f32 z) {
    P p;
    T *t = &(*a->list)[a->items[i].tex];

    if (t->tex == 0) {
        func_002A6A80(D_003FC3E8, (*a->list)->unk4, (*a->list)->unk0);
        for (;;) {
        }
    }
    p.a = a;
    p.attr = attr;
    p.z = z;
    __th_PolygonEntry(i, 6, &p, (attr >> 4) & 2, 0);
}
