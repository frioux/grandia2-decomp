/* score 455: registers of the header set-up and the order of the zero stores. */
#include "common.h"

typedef struct  {
    u8 unk0[0xC];
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Draw;
typedef struct  {
    s32 count;
    s32 type;
    u32 tag;
    s32 unkC;
} MeshHead;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    u8 unk10[0x10];
    s32 unk20;
    s32 unk24;
    s32 unk28;
    f32 q;
} Vert;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    u8 unkC[0x34];
} Point;
typedef struct  {
    MeshHead *mesh;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} MeshSlot;
extern s32 vtxpool_list();
extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern Point *D_002E6C0C;
extern Draw D_B891B8;
extern MeshSlot sysHeapNodes[];

void func_00261460(s16 *indices) {
    s32 count;
    s32 extra;
    s32 i;
    s32 j;
    Point *points;
    MeshHead *mesh;
    Vert *v;
    int flags = *indices;
    count = flags & 0x3FFF;
    extra = (flags & 0xC000) >> 14;
    points = D_002E6C0C;
    D_B891B8.unk1C = (njBlendSrcMode << 4) | njBlendDstMode;
    D_B891B8.unk20 = 0x1000;
    D_B891B8.unk18 = 5;
    D_B891B8.unk28 = 3;
    D_B891B8.unk10 = 0;
    D_B891B8.unk2C = 0;
    indices++;
    D_B891B8.unk24 = vtxpool_list((count * 0x90) + 0x10, flags);
    mesh = sysHeapNodes[D_B891B8.unk24].mesh;
    mesh->type = 1;
    D_B891B8.unkC = 1;
    mesh->tag = 0x56545848;
    mesh->count = count;
    v = (Vert *) (mesh + 1);
    for (i = 0; i < count; i++) {
        for (j = 2; j >= 0; j--) {
            Point *p = &points[*(indices++)];
            v->x = p->x;
            v->y = p->y;
            v++;
            v->z = p->z;
            v->unk20 = 0;
            v->unk28 = 0;
            v->q = 0.4f;
            v->unk24 = 0;
        }
        indices += extra;
    }
}
