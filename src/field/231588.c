#include "common.h"

typedef struct {
    u32 flags;
    f32 angle;
    u8 pad8[0xC];
} S2498B8;

typedef struct {
    s32 unk0;
    s32 unk4;
} S249908;

extern s16 gLaneGameLane;
extern u16 gLaneGameScore;
extern S2498B8 gLaneGameTargets[];
extern S249908 *gLaneGameItemModels[];
extern s32 SndAlloc(s32);
extern void SndPlay(s32, s32);

s32 LaneGameTryCatch(void) {
    s32 i = gLaneGameLane;
    S2498B8 *e = &gLaneGameTargets[i];
    s32 flags = e->flags;
    s32 result = 0;

    if ((flags & 1) && __builtin_fabsf(e->angle - 0.0f) < 70.0f) {
        e->flags = flags & -2;
        result = 1;
        gLaneGameItemModels[i]->unk4 |= 8;
        gLaneGameScore++;
        SndPlay(SndAlloc(9), 9);
    }
    return result;
}
