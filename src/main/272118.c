#include "common.h"

extern u32 thTexBoundId;

void thTexResetBound(void) {
    thTexBoundId = 0xFFFFFFFF;
}

extern s32 thTexClutGsAddr[];
extern u32 thTexWorkGsAddr;
extern char D_003FE338[];
extern s32 gsMemAllocTexture(s32, s32, s32);
extern void thTexBufferInit(void);
extern void thTexMan_Init(void);
extern void scePrintf(char *, ...);

void thTexInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        thTexClutGsAddr[i] = gsMemAllocTexture(0x10, 0x10, 0);
    }
    thTexBufferInit();
    thTexWorkGsAddr = gsMemAllocTexture(0x200, 0x200, 0);
    if (thTexWorkGsAddr == 0xFFFFFFFD) {
        scePrintf(D_003FE338, 0xFFFFFFFD, 0xFFFFFFFD);
        for (;;) {
        }
    }
    thTexMan_Init();
}
