#include "common.h"

typedef struct {
    u8 pad0[0x48];
    s32 used;
    u8 pad4C[0x208];
} Unit001185B8;

typedef struct {
    s32 unk0[4];
} Entry001185B8;

extern s32 D_16CC30[];
extern Entry001185B8 *D_16CC60[];
extern Unit001185B8 D_00161B18[];
extern Entry001185B8 *D_0016CC60;

extern void func_001182E8(Unit001185B8 *);

Entry001185B8 *UnitPartPosition(u32 unit, s32 index) {
    if (unit >= 12 || D_00161B18[unit].used == 0) {
        return D_0016CC60;
    }
    if (D_16CC30[unit] == 0) {
        func_001182E8(&D_00161B18[unit]);
    }
    return &D_16CC60[unit][index];
}
