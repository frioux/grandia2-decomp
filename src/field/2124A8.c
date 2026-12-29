#include "common.h"
#include "field_camera.h"

typedef struct FldPath {
    s16 id;
    s16 nodeStart;
    s16 nodeCount;
    s16 eventStart;
    s16 eventCount;
    u8 padA[2];
} FldPath;
extern FldPath *D_0023953C;
extern s32 D_002395AC;

s32 func_001E4898(FldPath *);
void CamScrPathStart(CamScrPath *arg0, s16 arg1) {
    s32 i;
    s32 found;
    s32 r;

    found = -1;
    for (i = 0; i < D_002395AC; i++) {
        if (D_0023953C[i].id == arg1) {
            found = i;
            break;
        }
    }
    if (found < 0 || (r = func_001E4898(&D_0023953C[found])) < 0) {
        arg0->active = 0;
        return;
    }
    if (r & 0x10000) {
        arg0->type = 1;
        r &= 0xFF;
        arg0->idx = r;
        arg0->count = D_002390EC->bigUsed[r];
    } else {
        arg0->type = 0;
        r &= 0xFF;
        arg0->idx = r;
        arg0->count = D_002390EC->smallUsed[r];
    }
    arg0->frame = 0;
    arg0->active = 1;
}
