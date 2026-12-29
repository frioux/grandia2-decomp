#include "common.h"

typedef struct {
    s32 unk0;
    u8 pad4[0xC];
} Unk16D828;

extern f32 btlUnitDustDistance[];
extern Unk16D828 btlAttackAreaMarks[];
extern s32 btlUnitTurnRate[];

void BtlUnitMoveStateInit(void) {
    s32 i;

    f32 *p = btlUnitDustDistance;

    for (i = 0; i < 12; i++) {
        *p++ = 66.6f;
    }
    for (i = 0; i < 12; i++) {
        btlAttackAreaMarks[i].unk0 = 0;
    }
    for (i = 0; i < 12; i++) {
        btlUnitTurnRate[i] = 0x80;
    }
}
