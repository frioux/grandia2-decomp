#include "common.h"

typedef struct {
    u32 id;
    s32 unk4;
    s32 unk8;
} E;
extern s32 thPaletteBankLoaded[];
extern E thTexBuffers[];

void thTexBufferInit(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        thPaletteBankLoaded[i] = 0;
    }
    for (i = 0; i < 0x14F; i++) {
        thTexBuffers[i].id = -1;
        thTexBuffers[i].unk4 = 0;
        thTexBuffers[i].unk8 = 0;
    }
}
