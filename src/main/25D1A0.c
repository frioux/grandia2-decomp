#include "common.h"

extern char D_003FD080[];
extern void scePrintf(char *);
extern s32 njPolygonCullingMode;
extern s32 njCheapShadowMode;
extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern s32 njTexFilterMode;
extern s32 njTexClamp;
extern s32 njTexFlip;
extern s32 D_002E8470;
extern s32 njTexShadingMode;
extern s32 njMipmapAdjustValue;
extern s32 njSuperSample;

void njSetSizeYUV420(void) {
    scePrintf(D_003FD080);
}

void njSetSystemAttr(void *arg0) {
    njTexFilterMode = *(s32 *)((u8 *)(arg0) + 0);
    njTexClamp = *(s32 *)((u8 *)(arg0) + 4);
    njTexFlip = *(s32 *)((u8 *)(arg0) + 8);
    njPolygonCullingMode = *(s32 *)((u8 *)(arg0) + 0xC);
    njCheapShadowMode = *(s32 *)((u8 *)(arg0) + 0x10);
    njMipmapAdjustValue = (s32) *(s8 *)((u8 *)(arg0) + 0x14);
    njSuperSample = (s32) *(s8 *)((u8 *)(arg0) + 0x15);
    njBlendSrcMode = (s32) *(s8 *)((u8 *)(arg0) + 0x16);
    njBlendDstMode = (s32) *(s8 *)((u8 *)(arg0) + 0x17);
    D_002E8470 = (s32) *(s8 *)((u8 *)(arg0) + 0x18);
    njTexShadingMode = (s32) *(s8 *)((u8 *)(arg0) + 0x19);
}
