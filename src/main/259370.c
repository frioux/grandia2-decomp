#include "common.h"

extern char D_003FC5C8[];
extern void scePrintf(char *);
extern s32 njPolygonCullingMode;
extern s32 njCheapShadowMode;
extern u8 njBlendSrcMode;
extern u8 njBlendDstMode;
extern s32 njTexFilterMode;
extern s32 njTexClamp;
extern s32 njTexFlip;
extern u8 D_002E8470;
extern u8 njTexShadingMode;
extern u8 njMipmapAdjustValue;
extern u8 njSuperSample;

void njGetPlaneNormal2(void) {
    scePrintf(D_003FC5C8);
}

void njGetSystemAttr(void *arg0) {
    *(s32 *)((u8 *)(arg0) + 0) = (s32) njTexFilterMode;
    *(s32 *)((u8 *)(arg0) + 4) = (s32) njTexClamp;
    *(s32 *)((u8 *)(arg0) + 8) = (s32) njTexFlip;
    *(s32 *)((u8 *)(arg0) + 0xC) = (s32) njPolygonCullingMode;
    *(s32 *)((u8 *)(arg0) + 0x10) = (s32) njCheapShadowMode;
    *(u8 *)((u8 *)(arg0) + 0x14) = (u8) njMipmapAdjustValue;
    *(u8 *)((u8 *)(arg0) + 0x15) = (u8) njSuperSample;
    *(u8 *)((u8 *)(arg0) + 0x16) = (u8) njBlendSrcMode;
    *(u8 *)((u8 *)(arg0) + 0x17) = (u8) njBlendDstMode;
    *(u8 *)((u8 *)(arg0) + 0x18) = (u8) D_002E8470;
    *(u8 *)((u8 *)(arg0) + 0x19) = (u8) njTexShadingMode;
}
