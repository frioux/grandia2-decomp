#include "common.h"

extern void EffSpawnModelEffects(s32);
extern void scePrintf(s32 *);
extern s32 D_003FC478;

void njFree(s32 arg0) {
    scePrintf(&D_003FC478);
    EffSpawnModelEffects(arg0);
}
