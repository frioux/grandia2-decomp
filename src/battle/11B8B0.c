#include "common.h"

extern s32 btlPartDispCount[];
extern s32 btlPartDispTable[][32];

void UnitHiddenNodesInit(void) {
    s32 *loaded = btlPartDispCount;
    s32 *slot;
    s32 i;
    s32 j;

    for (i = 0; i < 12; i++) {
        *loaded++ = 0;
        slot = btlPartDispTable[i];
        for (j = 0; j < 16; j++) {
            *slot++ = 0;
        }
    }
}
