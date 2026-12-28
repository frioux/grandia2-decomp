/* permuter best, score 10 (it may carry permuter constructs). */
#include "common.h"

typedef struct  {
    s64 m[8];
} __attribute__((packed)) M;
extern M *njCurrentMatrix;
extern s32 njMatrixStackSize;
extern s32 njMatrixStackDepth;
extern char D_003FCB98[];
extern void scePrintf(char *);

s32 njPushMatrix(M *m) {
    M *src;
    if (njMatrixStackDepth >= njMatrixStackSize) {
        scePrintf(D_003FCB98);
        return 0;
    }
    src = m;
    if (src == 0) {
        if (njMatrixStackSize || njMatrixStackDepth) {
            src = njCurrentMatrix;
        } else {
            src = njCurrentMatrix;
        }
    }
    njCurrentMatrix++;
    *njCurrentMatrix = *src;
    njMatrixStackDepth++;
    return 1;
}
