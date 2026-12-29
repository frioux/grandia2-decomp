#include "common.h"

extern u32 *vifDmaTagPtr;
extern u8 *gsPacketPtr;
extern s32 vifBuildIndex;
extern u8 vifPacketData[][0x200000];
extern char D_003FD628[];
extern s32 printf(const char *, ...);
extern void vifAlignQword(void);

void vifCloseDmaTag(void) {
    u8 *end;
    u32 *tag;
    s32 n;

    vifAlignQword();
    tag = vifDmaTagPtr;
    end = gsPacketPtr;
    n = (s32)(end - (u8 *)vifPacketData - vifBuildIndex * 0x200000) >> 2;
    *tag |= ((end - (u8 *)tag) >> 4) - 1;
    if (n > 0x80000) {
        printf(D_003FD628, end);
        for (;;) {
        }
    }
    vifDmaTagPtr = (u32 *)gsPacketPtr;
}
