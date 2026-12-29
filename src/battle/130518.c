#include "common.h"
#include "battle.h"
#include "btl_actor.h"

typedef struct {
    s32 unk0[10];
    s32 unk28;
    s32 unk2C;
} Unk130518;
extern s32 pointTrails[];

void PointTrailSetColors(s32 i, s32 a, s32 b) {
    if (i >= 0 && pointTrails[i] != 0) {
        ((Unk130518 *)pointTrails[i])->unk28 = a;
        ((Unk130518 *)pointTrails[i])->unk2C = b;
    }
}
