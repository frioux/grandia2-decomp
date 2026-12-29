/* Ninja chunk materials, and modifier volumes. */
#include "common.h"

typedef struct {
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

typedef struct {
    s32 count;
    s32 type;
    u32 tag;
    s32 unkC;
} MeshHead;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    u8 unk10[0x10];
    f32 r;
    f32 g;
    f32 b;
    f32 q;
} Vert;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 unkC[0x34];
} Point;

typedef struct {
    MeshHead *mesh;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} MeshSlot;

extern u32 njCnkDiffuseColor;
extern f32 njCnkDiffuseAlpha, njCnkDiffuseR, njCnkDiffuseG, njCnkDiffuseB;
extern u32 njCnkAmbientColor;
extern f32 njCnkAmbientR;
extern f32 njCnkAmbientG;
extern f32 njCnkAmbientB;
extern u32 njCnkSpecularColor;
extern f32 njCnkSpecularR;
extern f32 njCnkSpecularG;
extern f32 njCnkSpecularB;
extern s32 vtxpool_list(s32);
extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern Point *njVertexBuffer;
extern Draw thModifierVolumeNode;
extern MeshSlot sysHeapNodes[];

void njCnkSetDiffuse(u32 c) {
    njCnkDiffuseColor = c;
    njCnkDiffuseAlpha = (s32)(c >> 25) * (1.0f / 128.0f);
    njCnkDiffuseR = (s32)((c >> 16) & 0xFF) * 0.00392157f;
    njCnkDiffuseG = (s32)((c & 0xFF00) >> 8) * 0.00392157f;
    njCnkDiffuseB = (s32)(c & 0xFF) * 0.00392157f;
}

void njCnkSetAmbient(u32 c) {
    njCnkAmbientColor = c;
    njCnkAmbientR = (s32)((c >> 16) & 0xFF) * 0.00392157f;
    njCnkAmbientG = (s32)((c & 0xFF00) >> 8) * 0.00392157f;
    njCnkAmbientB = (s32)(c & 0xFF) * 0.00392157f;
}

void njCnkSetSpecular(u32 c) {
    njCnkSpecularColor = c;
    njCnkSpecularR = (s32)((c >> 16) & 0xFF) * 0.00392157f;
    njCnkSpecularG = (s32)((c & 0xFF00) >> 8) * 0.00392157f;
    njCnkSpecularB = (s32)(c & 0xFF) * 0.00392157f;
}

void thModifierVolumeGenerate(s16 *indices) {
    s32 index;
    s32 count;
    s32 extra;
    s32 i;
    s32 j;
    Point *points;
    Point *p;
    MeshHead *mesh;
    Vert *v;

    index = *indices;
    count = index & 0x3FFF;
    extra = (index & 0xC000) >> 14;
    points = njVertexBuffer;
    thModifierVolumeNode.unk18 = 5;
    thModifierVolumeNode.unk1C = (njBlendSrcMode << 4) | njBlendDstMode;
    thModifierVolumeNode.unk20 = 0x1000;
    thModifierVolumeNode.unk28 = 3;
    thModifierVolumeNode.unk10 = 0;
    thModifierVolumeNode.unk2C = 0;
    indices++;
    thModifierVolumeNode.unk24 = vtxpool_list((count * 0x90) + 0x10);
    mesh = sysHeapNodes[thModifierVolumeNode.unk24].mesh;
    mesh->type = 1;
    thModifierVolumeNode.unkC = 1;
    mesh->tag = 0x56545848;
    mesh->count = count;
    v = (Vert *) (mesh + 1);
    for (i = 0; i < count; i++) {
        for (j = 0; j < 3; j++) {
            index = *indices++;
            p = (Point *) ((index << 6) + (u32) points);
            v->x = p->x;
            v->y = p->y;
            v->z = p->z;
            v->r = 0.0f;
            v->g = 0.0f;
            v->b = 0.0f;
            v->q = 0.4f;
            v++;
        }
        indices += extra;
    }
}
