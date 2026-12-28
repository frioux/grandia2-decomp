#include "common.h"

typedef struct  {
    u32 unk0;
    void *unk4;
    s32 unk8;
} E;
extern E D_00DBBEA0[];
extern u32 mapModelCount;
extern s32 EffSpawnModelEffects(void *);

void MapModelAttachEffects(void) {
    u32 i;
    for (i = 0; i < mapModelCount; i++) {
        EffSpawnModelEffects(D_00DBBEA0[i].unk4);
    }
}
