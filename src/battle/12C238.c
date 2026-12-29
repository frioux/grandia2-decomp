#include "common.h"

void PtclBtlDustRelease(void) {
}

#pragma oldas

typedef struct PtclBtlDust {
    f32 unk0;
    f32 unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} PtclBtlDust;
extern PtclBtlDust ptclBtlDustPool[128];
PtclBtlDust *PtclBtlDustAlloc(void) {
    s32 i; PtclBtlDust *p; PtclBtlDust *r;
p = ptclBtlDustPool; for (i = 0; i < 128; i++, p++) { if (p->unk0 <= 0.0f) break; } r = p; if (i >= 128) r = ((void *)0); return r; }
