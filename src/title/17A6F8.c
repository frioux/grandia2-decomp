#include "common.h"

extern void *CardGetPort();
extern void CardMount(s32);
extern void CardClearFileList();
extern s32 gCardState;

void CardStartMount(s32 arg0) {
    void *temp_v0;
    temp_v0 = CardGetPort();
    if (((u32) (*((u32 *) (((u8 *) temp_v0) + 0x54)))) > 0xDFFFU) {
        *((s32 *) (((u8 *) temp_v0) + 0x4C)) = 0;
        *((u32 *) (((u8 *) temp_v0) + 0x54)) = 0U;
        *((s32 *) (((u8 *) temp_v0) + 0x58)) = 0;
        return;
    }
    CardMount(arg0);
    CardClearFileList();
    gCardState = 5;
}
