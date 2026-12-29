/* Ninja particles. */
#include "common.h"
#include "ninja.h"

/* a whole matrix, for copying one */
typedef struct {
    NJS_MATRIX m;
} MatrixCopy;

extern void scePrintf(const char *format, ...);
extern s32 njMatrixStackSize;
extern s32 njMatrixStackDepth;
extern u32 njDrawFlags;
extern s32 njQuadGbix;
extern s32 njQuadColor;

void njPtclDrawModel(void) {
    scePrintf(STR_003FCA58);
}

void njPtclDrawMotion(void) {
    scePrintf(STR_003FCA70);
}

void njPtclDrawObject(void) {
    scePrintf(STR_003FCA88);
}

void njPtclDrawPolygon(void) {
    scePrintf(STR_003FCAA0);
}

void njPtclDrawPolygon2(void) {
    scePrintf(STR_003FCAB8);
}

void njPtclDrawShapeMotion(void) {
    scePrintf(STR_003FCAD0);
}

void njPtclDrawSprite(void) {
    scePrintf(STR_003FCAE8);
}

void njPtclPolygonEnd(void) {
    scePrintf(STR_003FCB00);
}

void njPtclPolygonStart(void) {
    scePrintf(STR_003FCB18);
}

void njPtclSpriteEnd(void) {
    scePrintf(STR_003FCB30);
}

void njPtclSpriteStart(void) {
    scePrintf(STR_003FCB48);
}

void njPtclStrip(void) {
    scePrintf(STR_003FCB60);
}

void njPtclStripEnd(void) {
    scePrintf(STR_003FCB70);
}

void njPtclStripStart(void) {
    scePrintf(STR_003FCB80);
}

/* push a copy of m, or of the top matrix, on the matrix stack */
s32 njPushMatrix(NJS_MATRIX *m) {
    NJS_MATRIX *src;

    if (njMatrixStackDepth >= njMatrixStackSize) {
        scePrintf(STR_003FCB98, njMatrixStackDepth, njMatrixStackSize);
        return 0;
    }
    src = m;
    if (src == 0) {
        src = (NJS_MATRIX *)njCurrentMatrix;
    }
    njCurrentMatrix += 16;
    *(MatrixCopy *)njCurrentMatrix = *(MatrixCopy *)src;
    njMatrixStackDepth++;
    return 1;
}

s32 njPushMatrixEx(void) {
    return njPushMatrix(0);
}

void njQuadTextureEnd(void) {
    njDrawFlags &= 0xFFFFFFFE;
}

/* the flags of njDrawFlags: 1 quad textures on, 2 with blending */
void njQuadTextureStart(s32 trans) {
    njDrawFlags |= 1;
    if (trans == 1) {
        njDrawFlags |= 3;
    } else {
        njDrawFlags &= ~2;
    }
    njQuadGbix = -1;
    njQuadColor = 0x7FFFFFFF;
}
