#include "common.h"

typedef struct {
    u8 pad0[0x48];
    s32 used;
    u8 pad4C[0x208];
} Unit001185B8;

typedef struct {
    s32 unk0[4];
} Entry001185B8;

extern s32 btlUnitSpheresValid[];
extern Entry001185B8 *btlUnitSpheres[];
extern Unit001185B8 btlUnits[];

extern void UnitPartsUpdate(Unit001185B8 *);

Entry001185B8 *UnitPartPosition(u32 unit, s32 index) {
    if (unit >= 12 || btlUnits[unit].used == 0) {
        return btlUnitSpheres[0];
    }
    if (btlUnitSpheresValid[unit] == 0) {
        UnitPartsUpdate(&btlUnits[unit]);
    }
    return &btlUnitSpheres[unit][index];
}
