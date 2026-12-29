/* score 532: the disc saves one register fewer (it does not hoist the store's address). */
#include "common.h"

extern u32 *vifDmaTagPtr;
extern u32 *gsPacketPtr;
extern volatile s32 vifBuildIndex;
extern volatile s32 vifBufferState[];
extern volatile u8 vifPacketData[][0x200000];
extern volatile s32 vifUnpackTotalBytes;
extern void DisableIntc(s32);
extern void EnableIntc(void);

s32 vifPacketBegin(void) {
    while (1) {
        if ((vifBufferState[vifBuildIndex] == 0) || (vifBufferState[vifBuildIndex] == 4)) {
            DisableIntc(2);
            vifBufferState[vifBuildIndex] = 1;
            vifDmaTagPtr = (u32 *) vifPacketData[vifBuildIndex];
            gsPacketPtr = vifDmaTagPtr;
            EnableIntc();
            break;
        }
        if (vifBufferState[vifBuildIndex] == 1) {
            gsPacketPtr = vifDmaTagPtr;
            break;
        }
    }
    {
        s32 n = vifBuildIndex;
        vifUnpackTotalBytes = 0;
        return n;
    }
}
