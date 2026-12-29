/* Ninja particles. */
#include "common.h"
#include "ninja.h"

/* a matrix copied as one block */
typedef struct {
    NJS_MATRIX m;
} MatrixBlock;

extern char D_003FCA58[];
extern void scePrintf(char *, ...);
extern char D_003FCA70[];
extern char D_003FCA88[];
extern char D_003FCAA0[];
extern char D_003FCAB8[];
extern char D_003FCAD0[];
extern char D_003FCAE8[];
extern char D_003FCB00[];
extern char D_003FCB18[];
extern char D_003FCB30[];
extern char D_003FCB48[];
extern char D_003FCB60[];
extern char D_003FCB70[];
extern char D_003FCB80[];
extern s32 njMatrixStackSize;
extern s32 njMatrixStackDepth;
extern char D_003FCB98[];
extern u32 njDrawFlags;
extern s32 njQuadGbix;
extern s32 njQuadColor;

void njPtclDrawModel(void) {
    scePrintf(D_003FCA58);
}

void njPtclDrawMotion(void) {
    scePrintf(D_003FCA70);
}

void njPtclDrawObject(void) {
    scePrintf(D_003FCA88);
}

void njPtclDrawPolygon(void) {
    scePrintf(D_003FCAA0);
}

void njPtclDrawPolygon2(void) {
    scePrintf(D_003FCAB8);
}

void njPtclDrawShapeMotion(void) {
    scePrintf(D_003FCAD0);
}

void njPtclDrawSprite(void) {
    scePrintf(D_003FCAE8);
}

void njPtclPolygonEnd(void) {
    scePrintf(D_003FCB00);
}

void njPtclPolygonStart(void) {
    scePrintf(D_003FCB18);
}

void njPtclSpriteEnd(void) {
    scePrintf(D_003FCB30);
}

void njPtclSpriteStart(void) {
    scePrintf(D_003FCB48);
}

void njPtclStrip(void) {
    scePrintf(D_003FCB60);
}

void njPtclStripEnd(void) {
    scePrintf(D_003FCB70);
}

void njPtclStripStart(void) {
    scePrintf(D_003FCB80);
}

/* push a copy of m, or of the top matrix, on the matrix stack */
s32 njPushMatrix(f32 *m) {
    f32 *src;

    if (njMatrixStackDepth >= njMatrixStackSize) {
        scePrintf(D_003FCB98, njMatrixStackDepth, njMatrixStackSize);
        return 0;
    }
    src = m;
    if (src == 0) {
        src = njCurrentMatrix;
    }
    njCurrentMatrix += 16;
    *(MatrixBlock *)njCurrentMatrix = *(MatrixBlock *)src;
    njMatrixStackDepth++;
    return 1;
}

s32 njPushMatrixEx(void) {
    return njPushMatrix(0);
}

void njQuadTextureEnd(void) {
    njDrawFlags &= 0xFFFFFFFE;
}

void njQuadTextureStart(s32 mode) {
    njDrawFlags |= 1;
    if (mode == 1) {
        njDrawFlags |= 3;
    } else {
        njDrawFlags &= ~2;
    }
    njQuadGbix = -1;
    njQuadColor = 0x7FFFFFFF;
}
