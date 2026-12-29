#include "common.h"

extern s32 njPolygonCullingMode;
extern char D_003FC9D0[];
extern void scePrintf(const char *);
extern s32 njCurrentMatrix;
extern s32 njMatrixStackDepth;
extern s32 njPopMatrix(s32);

void njPolygonCulling(s32 value) {
    njPolygonCullingMode = value;
}

void njPolygonCullingSize(void) {
    scePrintf(D_003FC9D0);
}

s32 njPopMatrix(s32 arg0) {
    if (njMatrixStackDepth == arg0) {
        return 0;
    }
    njMatrixStackDepth -= arg0;
    njCurrentMatrix -= arg0 << 6;
    return 1;
}

s32 njPopMatrixEx(void) {
    return njPopMatrix(1);
}

extern s32 njPrintQueueLength;
extern char njPrintQueue[];
extern char D_003FC9E8[];
extern s32 strlen(const char *);
extern s32 toupper(s32);

void njPrintAdd(s32 pos, const char *str) {
    s32 i;
    s32 len = strlen(str);

    njPrintQueue[njPrintQueueLength++] = pos >> 16;
    njPrintQueue[njPrintQueueLength++] = pos - 1;
    for (i = 0; i < len + 1; i++) {
        njPrintQueue[njPrintQueueLength++] = toupper(*str++);
    }
    if (njPrintQueueLength >= 0x800) {
        scePrintf(D_003FC9E8);
    }
}
