#include "common.h"
#include "battle.h"

extern u8 *gTutorial;

s32 TutorialAllowChoice(s32 value) {
    u8 *p = gTutorial;
    s32 current = *(s32 *)(p + 0x1C);

    if (current >= 8 || value == current) {
        *(s32 *)(p + 0x20) = value;
        return 1;
    }
    return 0;
}
