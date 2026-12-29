#include "common.h"

extern void FlushCache(s32);
extern void vifPacketBegin();
extern void vifAddCntTag();
extern void vifCloseDmaTag();
extern void vifPacketEnd();
extern void vifPacketSend();
extern s32 vifUnpackTotalBytes;

void vifPacketFlush(void) {
    if (vifUnpackTotalBytes != 0) {
        vifCloseDmaTag();
        vifPacketEnd();
        FlushCache(0);
        vifPacketSend();
        vifPacketBegin();
        vifAddCntTag();
    }
}
