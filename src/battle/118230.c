#include "common.h"

typedef struct {
    u8 pad0[0x20];
    s32 root;
    u8 pad24[0x24];
    s32 used;
    u8 pad4C[0x208];
} Unit00118230;

extern s32 btlUnitSpheresValid[];
extern void *btlUnitSpheres[];
extern Unit00118230 btlUnits[];
extern s32 modelNodeHook;
extern void ModelTreeCountNodes(s32, s32 *);
extern void *BattleAlloc(s32);

void UnitPartsInit(void) {
    s32 i;
    s32 j;
    s32 count;
    s32 *loaded = btlUnitSpheresValid;
    Unit00118230 *unit;

    for (j = 0; j < 12; j++) {
        *loaded++ = 0;
    }
    unit = btlUnits;
    for (i = 0; i < 12; i++, unit++) {
        if (unit->used != 0) {
            count = 0;
            ModelTreeCountNodes(unit->root, &count);
            btlUnitSpheres[i] = BattleAlloc((count + 1) * 16);
        } else {
            btlUnitSpheres[i] = NULL;
        }
    }
    modelNodeHook = -1;
}
