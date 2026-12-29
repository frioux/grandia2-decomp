#include "common.h"

extern void vifAlignQword();
extern s32 vifRecordEndPtr;
extern s32 gsPacketPtr;

void vifRecordEnd(void) {
    vifAlignQword();
    vifRecordEndPtr = gsPacketPtr;
}

extern volatile s32 vifBuildIndex;
extern volatile s32 vifBufferState[];

void vifWaitPacketSent(void) {
    s32 i;

    while (vifBufferState[vifBuildIndex ^ 1] == 2) {
        for (i = 0; i < 100 && vifBufferState[vifBuildIndex ^ 1] == 2; i++) {
        }
    }
}
