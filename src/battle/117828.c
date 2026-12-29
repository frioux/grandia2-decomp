#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 pad8[3];
    s32 unk14;
    s32 unk18;
} Unk16CC10;

extern Unk16CC10 btlFade;

void BtlFadeInit(void) {
    btlFade.unk0 = 0;
    btlFade.unk14 = 8;
    btlFade.unk18 = 6;
}
