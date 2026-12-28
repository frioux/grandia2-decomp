/* score 65 */
#include "common.h"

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
    f32 unk20;
    f32 unk24;
    f32 unk28;
    u8 pad2C[4];
} PtclBtlDust;
extern PtclBtlDust D_0016D958[128];
PtclBtlDust *func_0012C240(void) {
    s32 i; PtclBtlDust *p; PtclBtlDust *r;
p = D_0016D958; for (i = 0; i < 128; i++, p++) { if (p->unk0 <= 0.0f) break; } r = p; if (i >= 128) r = ((void *)0); return r; }
