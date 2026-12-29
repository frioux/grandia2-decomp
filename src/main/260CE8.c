#include "common.h"

extern s32 vifRecordEndPtr;
extern s32 vifRecordStart;

s32 vifRecordGetSize(void) {
    return vifRecordEndPtr - vifRecordStart;
}

extern void DisableIntc(s32);
extern void EnableIntc(s32);
extern void InvalidDCache(void *, void *);
extern void dmaSync(s32, s32);
extern void dmaSend(s32, void *);
extern s32 vifReadyIndex;
extern s32 vifLastSentIndex;
extern volatile s32 vifBufferState[];
extern u8 vifPacketData[][0x200000];
extern s32 vifSendingIndex;
extern u8 vifPacketBufferEnd[];

s32 vifPacketSend(void) {
    s32 n;

    if (vifReadyIndex == -1 && vifLastSentIndex == vifReadyIndex) {
        return;
    }
    n = vifReadyIndex == -1 ? vifLastSentIndex : vifReadyIndex;
    if (vifBufferState[n] != 2 && vifBufferState[n] != 4) {
        return;
    }
    while (vifSendingIndex != -1) {
        dmaSync(1, 1);
    }
    DisableIntc(2);
    vifSendingIndex = n;
    vifBufferState[n] = 3;
    if (vifReadyIndex != -1) {
        vifReadyIndex = -1;
    } else {
        vifLastSentIndex = vifReadyIndex;
    }
    *(volatile s32 *)0x10000800 = 0;
    InvalidDCache(vifPacketData[vifSendingIndex], vifPacketBufferEnd);
    dmaSend(1, vifPacketData[vifSendingIndex]);
    EnableIntc(2);
    return vifSendingIndex;
}
