#include "common.h"

extern s32 sceDmaGetChan();
extern s32 dmaChannels;

void dmaOpenChannel(s32 arg0) {
    *((s32 *) ((arg0 * 4) + ((u8 *) (&dmaChannels)))) = sceDmaGetChan();
}

extern volatile u32 *dmaChcrRegs[];

s32 dmaSync(s32 channel, s32 wait) {
    s32 i;

    if (wait != 0) {
        volatile u32 *reg = dmaChcrRegs[channel];

        if (*reg & 0x100) {
            do {
                for (i = 0x31; i >= 0; i--) {
                }
            } while (*reg & 0x100);
        }
    } else {
        return *dmaChcrRegs[channel] & 0x100;
    }
    return 0;
}
