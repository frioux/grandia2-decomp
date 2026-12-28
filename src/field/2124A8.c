#include "common.h"

struct CamScrPath;
void CamScrPathStart(struct CamScrPath *, s16);

typedef struct FldPath {
    s16 id;
    s16 nodeStart;
    s16 nodeCount;
    s16 eventStart;
    s16 eventCount;
    u8 padA[2];
} FldPath;
extern FldPath *fldPathTable;
extern s32 fldPathCount;

typedef struct MapPathSmall {
    f32 x[64];
    f32 y[64];
    f32 z[64];
} MapPathSmall;

typedef struct MapPathBig {
    f32 x[0x220];
    f32 y[0x220];
    f32 z[0x220];
} MapPathBig;

typedef struct MapPathWork {
    f32 x[20];
    f32 y[20];
    f32 z[20];
    f32 e[20];
    f32 c[20];
    f32 px[0x220];
    f32 py[0x220];
    f32 pz[0x220];
    MapPathSmall small[8];
    MapPathBig big[8];
    s16 smallUsed[8];
    s16 bigUsed[8];
} MapPathWork;
extern MapPathWork *mapPathWork;

typedef struct CamScrPath {
    s16 type;
    s16 idx;
    s32 count;
    f32 x;
    f32 y;
    f32 z;
    s32 active;

    s16 frame;
} CamScrPath;
s32 MapPathBuild(FldPath *);
void CamScrPathStart(CamScrPath *arg0, s16 arg1) {
    s32 i;
    s32 found;
    s32 r;

    found = -1;
    for (i = 0; i < fldPathCount; i++) {
        if (fldPathTable[i].id == arg1) {
            found = i;
            break;
        }
    }
    if (found < 0 || (r = MapPathBuild(&fldPathTable[found])) < 0) {
        arg0->active = 0;
        return;
    }
    if (r & 0x10000) {
        arg0->type = 1;
        r &= 0xFF;
        arg0->idx = r;
        arg0->count = mapPathWork->bigUsed[r];
    } else {
        arg0->type = 0;
        r &= 0xFF;
        arg0->idx = r;
        arg0->count = mapPathWork->smallUsed[r];
    }
    arg0->frame = 0;
    arg0->active = 1;
}
