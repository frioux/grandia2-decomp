#include "common.h"

extern char D_003FC5C8[];
extern void scePrintf(char *);
extern s32 D_002E715C;
extern s32 D_002E7164;
extern u8 njBlendSrcMode;
extern u8 njBlendDstMode;
extern s32 D_002E8464;
extern s32 D_002E8468;
extern s32 D_002E846C;
extern u8 D_002E8470;
extern u8 D_002E8474;
extern u8 D_002E8478;
extern u8 D_002E847C;

void njGetPlaneNormal2(void) {
    scePrintf(D_003FC5C8);
}

void func_00259380(void *arg0) {
    *(s32 *)((u8 *)(arg0) + 0) = (s32) D_002E8464;
    *(s32 *)((u8 *)(arg0) + 4) = (s32) D_002E8468;
    *(s32 *)((u8 *)(arg0) + 8) = (s32) D_002E846C;
    *(s32 *)((u8 *)(arg0) + 0xC) = (s32) D_002E715C;
    *(s32 *)((u8 *)(arg0) + 0x10) = (s32) D_002E7164;
    *(u8 *)((u8 *)(arg0) + 0x14) = (u8) D_002E8478;
    *(u8 *)((u8 *)(arg0) + 0x15) = (u8) D_002E847C;
    *(u8 *)((u8 *)(arg0) + 0x16) = (u8) njBlendSrcMode;
    *(u8 *)((u8 *)(arg0) + 0x17) = (u8) njBlendDstMode;
    *(u8 *)((u8 *)(arg0) + 0x18) = (u8) D_002E8470;
    *(u8 *)((u8 *)(arg0) + 0x19) = (u8) D_002E8474;
}
