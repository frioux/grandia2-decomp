/* Ninja's start-up: system, matrices, textures, vertex buffers. */
#include "common.h"
#include "ninja.h"

extern void scePrintf(const char *format, ...);
extern s32 njMatrixStackSize;
extern s32 njMatrixStackDepth;
extern s32 njVectorNormalize;
extern f32 *njMatrixStack;
extern s32 cnkMorphVertices;
extern void gsInitDisplay();
extern void thDrawInit();
extern s32 njVertexBuffer;
extern s32 njVSyncCallback;
extern NJS_TEXMEMLIST *njTexMemList;
extern u32 njTexMemCount;
extern s32 njTextureBuffer;
extern s32 njTextureBufferSize;
extern s32 thTexAutoGbix;
f32 njDetMatrix(NJS_MATRIX *);
void thMtxCopy(f32 *, f32 *);
extern f32 D_003FC668;

void njInitCacheTextureBuffer(void) {
    scePrintf(STR_003FC610);
}

/* at the origin, looking down -z, 60 degrees wide */
void njInitCamera(NJS_CAMERA *camera) {
    camera->pos.x = camera->pos.y = camera->pos.z = 0.0f;
    camera->vec.x = camera->vec.y = 0.0f;
    camera->vec.z = -1.0f;
    camera->roll = 0;
    camera->ang = 0x2AAA;
    camera->nclip = -1.0f;
    camera->fclip = -60000.0f;
    camera->unk28 = 1.0f;
    camera->unk2C.z = camera->unk2C.y = camera->unk2C.x = 0.0f;
    camera->unk38 = 1.0f;
    camera->unk3C = 0.0f;
}

/* the matrix stack of n matrices; v: njCalcVector makes unit vectors.  The
 * first matrix's x and y are turned round. */
void njInitMatrix(NJS_MATRIX *matrix, s32 n, s32 v) {
    f32 *m = (f32 *)matrix;

    njMatrixStackSize = n;
    njMatrixStackDepth = 1;
    njMatrixStack = m;
    njCurrentMatrix = m;
    njVectorNormalize = v;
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

/* the most textures the loader can hold */
#define NJ_TEXTURE_MAX 0x200

void njInitTexture(NJS_TEXMEMLIST *list, u32 count) {
    u32 i;

    njTexMemList = list;
    njTexMemCount = count;
    if (count > NJ_TEXTURE_MAX) {
        scePrintf(STR_003FC630, count, NJ_TEXTURE_MAX);
    }
    for (i = 0; i < count; i++) {
        njTexMemList[i].globalIndex = -1;
        njTexMemList[i].bank = -1;
        njTexMemList[i].texinfo.texsurface.pSurface = 0;
        njTexMemList[i].count = 0;
    }
}

void njInitTextureBuffer(s32 buffer, s32 size) {
    njTextureBuffer = buffer;
    njTextureBufferSize = size;
}

void thSetTexAutoGbix(s32 value) {
    thTexAutoGbix = value;
}

void njInitVertexBuffer(void) {
}

f32 njInnerProduct(NJS_VECTOR *v1, NJS_VECTOR *v2) {
    return (v1->x * v2->x) + (v1->y * v2->y) + (v1->z * v2->z);
}

s32 njInvertMatrix(NJS_MATRIX *matrix) {
    f32 *o = (f32 *)matrix;
    f32 m[16];
    f32 det;
    f32 inv;
    if (o == 0) {
        o = njCurrentMatrix;
    }
    det = njDetMatrix((NJS_MATRIX *)o);
    if (det == 0.0f) {
        o[15] = (o[14] = (o[13] = (o[12] = (o[11] = (o[10] = (o[9] = (o[8] = (o[7] = (o[6] = (o[5] = (o[4] = (o[3] = (o[2] = (o[1] = (o[0] = D_003FC668)))))))))))))));
        return 0;
    }
    do {
    }
    while (0);
    inv = 1.0f / det;
    thMtxCopy(m, o);
    o[0] = (((((((m[5] * m[10]) * m[15]) + ((m[6] * m[11]) * m[13])) + ((m[7] * m[9]) * m[14])) - ((m[7] * m[10]) * m[13])) - ((m[6] * m[9]) * m[15])) - ((m[5] * m[11]) * m[14])) * inv;
    o[4] = (-(((((((m[4] * m[10]) * m[15]) + ((m[6] * m[11]) * m[12])) + ((m[7] * m[8]) * m[14])) - ((m[7] * m[10]) * m[12])) - ((m[6] * m[8]) * m[15])) - ((m[4] * m[11]) * m[14]))) * inv;
    o[8] = (((((((m[4] * m[9]) * m[15]) + ((m[5] * m[11]) * m[12])) + ((m[7] * m[8]) * m[13])) - ((m[7] * m[9]) * m[12])) - ((m[5] * m[8]) * m[15])) - ((m[4] * m[11]) * m[13])) * inv;
    o[12] = (-(((((((m[4] * m[9]) * m[14]) + ((m[5] * m[10]) * m[12])) + ((m[6] * m[8]) * m[13])) - ((m[6] * m[9]) * m[12])) - ((m[5] * m[8]) * m[14])) - ((m[4] * m[10]) * m[13]))) * inv;
    o[1] = (-(((((((m[1] * m[10]) * m[15]) + ((m[2] * m[11]) * m[13])) + ((m[3] * m[9]) * m[14])) - ((m[3] * m[10]) * m[13])) - ((m[2] * m[9]) * m[15])) - ((m[1] * m[11]) * m[14]))) * inv;
    o[5] = (((((((m[0] * m[10]) * m[15]) + ((m[2] * m[11]) * m[12])) + ((m[3] * m[8]) * m[14])) - ((m[3] * m[10]) * m[12])) - ((m[2] * m[8]) * m[15])) - ((m[0] * m[11]) * m[14])) * inv;
    o[9] = (-(((((((m[0] * m[9]) * m[15]) + ((m[1] * m[11]) * m[12])) + ((m[3] * m[8]) * m[13])) - ((m[3] * m[9]) * m[12])) - ((m[1] * m[8]) * m[15])) - ((m[0] * m[11]) * m[13]))) * inv;
    o[13] = (((((((m[0] * m[9]) * m[14]) + ((m[1] * m[10]) * m[12])) + ((m[2] * m[8]) * m[13])) - ((m[2] * m[9]) * m[12])) - ((m[1] * m[8]) * m[14])) - ((m[0] * m[10]) * m[13])) * inv;
    o[2] = (((((((m[1] * m[6]) * m[15]) + ((m[2] * m[7]) * m[13])) + ((m[3] * m[5]) * m[14])) - ((m[3] * m[6]) * m[13])) - ((m[2] * m[5]) * m[15])) - ((m[1] * m[7]) * m[14])) * inv;
    o[6] = (-(((((((m[0] * m[6]) * m[15]) + ((m[2] * m[7]) * m[12])) + ((m[3] * m[4]) * m[14])) - ((m[3] * m[6]) * m[12])) - ((m[2] * m[4]) * m[15])) - ((m[0] * m[7]) * m[14]))) * inv;
    o[10] = (((((((m[0] * m[5]) * m[15]) + ((m[1] * m[7]) * m[12])) + ((m[3] * m[4]) * m[13])) - ((m[3] * m[5]) * m[12])) - ((m[1] * m[4]) * m[15])) - ((m[0] * m[7]) * m[13])) * inv;
    o[14] = (-(((((((m[0] * m[5]) * m[14]) + ((m[1] * m[6]) * m[12])) + ((m[2] * m[4]) * m[13])) - ((m[2] * m[5]) * m[12])) - ((m[1] * m[4]) * m[14])) - ((m[0] * m[6]) * m[13]))) * inv;
    o[3] = (-(((((((m[1] * m[6]) * m[11]) + ((m[2] * m[7]) * m[9])) + ((m[3] * m[5]) * m[10])) - ((m[3] * m[6]) * m[9])) - ((m[2] * m[5]) * m[11])) - ((m[1] * m[7]) * m[10]))) * inv;
    o[7] = (((((((m[0] * m[6]) * m[11]) + ((m[2] * m[7]) * m[8])) + ((m[3] * m[4]) * m[10])) - ((m[3] * m[6]) * m[8])) - ((m[2] * m[4]) * m[11])) - ((m[0] * m[7]) * m[10])) * inv;
    o[11] = (-(((((((m[0] * m[5]) * m[11]) + ((m[1] * m[7]) * m[8])) + ((m[3] * m[4]) * m[9])) - ((m[3] * m[5]) * m[8])) - ((m[1] * m[4]) * m[11])) - ((m[0] * m[7]) * m[9]))) * inv;
    o[15] = (((((((m[0] * m[5]) * m[10]) + ((m[1] * m[6]) * m[8])) + ((m[2] * m[4]) * m[9])) - ((m[2] * m[5]) * m[8])) - ((m[1] * m[4]) * m[10])) - ((m[0] * m[6]) * m[9])) * inv;
    return 1;
}
