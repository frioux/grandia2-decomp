#include "common.h"

typedef struct {
    u8 unk0[0x20];
    s32 unk20;
} Tutorial;

extern Tutorial *gTutorial;
extern s32 D_00161B60;
extern s32 D_001624B0;
extern s32 btlPhase;
extern s32 BtlResultIsAtStep(s32 a, s32 b);

/* What a tutorial script waits for. */
s32 TutorialCondition(u32 condition) {
    switch (condition) {
    case 0:
        if (D_00161B60 == 0x81) {
            return 1;
        }
        break;
    case 1:
        if (D_00161B60 != 0x81) {
            return 1;
        }
        break;
    case 2:
        if (D_001624B0 < 0x80) {
            return 1;
        }
        break;
    case 3:
        if (btlPhase == 2 && BtlResultIsAtStep(2, 0) != 0) {
            return 1;
        }
        break;
    case 4:
        if (btlPhase == 2 && BtlResultIsAtStep(3, 0) != 0) {
            return 1;
        }
        break;
    case 5:
        if (D_00161B60 < 0x80) {
            return 1;
        }
        break;
    case 6:
        if (gTutorial->unk20 != 8) {
            return 1;
        }
        break;
    }
    return 0;
}
