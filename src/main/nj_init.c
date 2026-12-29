/* Ninja's start-up: system, matrices, textures, vertex buffers. */
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    Vec a;
    Vec b;
    s32 unk18;
    s32 fov;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    Vec c;
    f32 unk38;
    f32 unk3C;
} C;

typedef struct {
    u32 id;
    u32 unk4;
    u8 unk8[0x2C];
    s32 unk34;
    u8 unk38[0x8];
    s16 unk40;
    u8 unk42[0x2];
} E;

extern char D_003FC610[];
extern void scePrintf(const char *format, ...);
extern s32 njMatrixStackSize;
extern s32 njMatrixStackDepth;
extern s32 njVectorNormalize;
extern f32 *njMatrixStack;
extern f32 *njCurrentMatrix;
extern s32 cnkMorphVertices;
extern void gsInitDisplay();
extern void thDrawInit();
extern s32 njVertexBuffer;
extern s32 njVSyncCallback;
extern E *njTexMemList;
extern u32 njTexMemCount;
extern char D_003FC630[];
extern s32 njTextureBuffer;
extern s32 njTextureBufferSize;

void njInitCacheTextureBuffer(void) {
    scePrintf(D_003FC610);
}

void njInitCamera(C *c) {
    c->a.x = c->a.y = c->a.z = 0.0f;
    c->b.x = c->b.y = 0.0f;
    c->b.z = -1.0f;
    c->unk18 = 0;
    c->fov = 0x2AAA;
    c->unk20 = -1.0f;
    c->unk24 = -60000.0f;
    c->unk28 = 1.0f;
    c->c.z = c->c.y = c->c.x = 0.0f;
    c->unk38 = 1.0f;
    c->unk3C = 0.0f;
}

void njInitMatrix(f32 *m, s32 a, s32 b) {
    njMatrixStackSize = a;
    njMatrixStackDepth = 1;
    njMatrixStack = m;
    njCurrentMatrix = m;
    njVectorNormalize = b;
    m[0] = -m[0];
    m[5] = -m[5];
}

void njInitPrint(void) {
}

void njCnkSetMorphVertices(s32 value) {
    cnkMorphVertices = value;
}

void njInitSystem(void) {
    njVertexBuffer = 0;
    thDrawInit();
    njVSyncCallback = 0;
    gsInitDisplay();
}

void njInitTexture(E *items, u32 count) {
    u32 i;
    E *p;

    njTexMemList = items;
    njTexMemCount = count;
    if (count > 0x200) {
        scePrintf(D_003FC630, count, 0x200);
    }
    for (i = 0; i < count; i++) {
        njTexMemList[i].id = -1;
        njTexMemList[i].unk4 = -1;
        njTexMemList[i].unk34 = 0;
        njTexMemList[i].unk40 = 0;
    }
}

void njInitTextureBuffer(s32 arg0, s32 arg1) {
    njTextureBuffer = arg0;
    njTextureBufferSize = arg1;
}
