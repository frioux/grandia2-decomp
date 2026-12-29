#include "common.h"

extern s32 vifReadyIndex;
extern volatile s32 vifBufferState[];
extern s32 vifSendingIndex;

void vifPacketDiscard(void) {
    if ((vifReadyIndex != (-1)) && (vifBufferState[vifReadyIndex] == 2)) {
        vifBufferState[vifReadyIndex] = 3;
        vifSendingIndex = -1;
        vifBufferState[vifReadyIndex] = 4;
        do { vifReadyIndex = -1; } while (0); /* a plain store gets the registers the other way round */
    }
}

extern volatile s32 vifBuildIndex;
extern s32 vifLastSentIndex;
extern u8 vifInitChain[];
extern void dmaOpenChannel(s32);
extern s32 dmaSync(s32, s32);
extern void dmaSend(s32, u8 *);
extern s32 vifDmaHandler(s32);
extern void AddDmacHandler();
extern void EnableDmac(s32);

void vifInit(void) {
    dmaOpenChannel(1);
    dmaSync(1, 1);
    dmaSend(1, vifInitChain);
    dmaSync(1, 1);
    vifBufferState[1] = 0;
    vifBufferState[0] = vifBufferState[1];
    vifReadyIndex = -1;
    vifSendingIndex = -1;
    vifLastSentIndex = -1;
    vifBuildIndex = 0;
    AddDmacHandler(1, vifDmaHandler, 0);
    EnableDmac(1);
}
