#include "common.h"

extern char D_003FD080[];
extern void scePrintf(char *);
extern s32 D_002E715C;
extern s32 D_002E7164;
extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern s32 D_002E8464;
extern s32 D_002E8468;
extern s32 D_002E846C;
extern s32 D_002E8470;
extern s32 D_002E8474;
extern s32 D_002E8478;
extern s32 D_002E847C;

void njSetSizeYUV420(void) {
    scePrintf(D_003FD080);
}

void func_0025D1B0(void *arg0) {
    D_002E8464 = *(s32 *)((u8 *)(arg0) + 0);
    D_002E8468 = *(s32 *)((u8 *)(arg0) + 4);
    D_002E846C = *(s32 *)((u8 *)(arg0) + 8);
    D_002E715C = *(s32 *)((u8 *)(arg0) + 0xC);
    D_002E7164 = *(s32 *)((u8 *)(arg0) + 0x10);
    D_002E8478 = (s32) *(s8 *)((u8 *)(arg0) + 0x14);
    D_002E847C = (s32) *(s8 *)((u8 *)(arg0) + 0x15);
    njBlendSrcMode = (s32) *(s8 *)((u8 *)(arg0) + 0x16);
    njBlendDstMode = (s32) *(s8 *)((u8 *)(arg0) + 0x17);
    D_002E8470 = (s32) *(s8 *)((u8 *)(arg0) + 0x18);
    D_002E8474 = (s32) *(s8 *)((u8 *)(arg0) + 0x19);
}
