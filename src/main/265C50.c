#include "common.h"

u16 thFloatToFixed4(f32 x) {
    u16 i = (s32)x;

    u16 high = i << 4;

    return high | (s32)((x - i) * 15.0f);
}

typedef struct {
    f32 x, y, z;
} Vec;
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    u32 color;
    Vec pos;
} L;
extern s32 thLightPacketCount;
extern L thLightPackets[];
extern f32 njCnkGaMultiLightRangeNear[], njCnkGaMultiLightRangeFar[], njCnkGaMultiLightSpecularIntensity[];
extern s32 njCnkGaMultiLightSpecular[];
extern f32 njCnkGaMultiLightColorR[], njCnkGaMultiLightColorG[], njCnkGaMultiLightColorB[];
extern Vec thGaLightPos[];
extern char D_003FD910[];
extern void scePrintf(const char *, s32);
extern u32 __th_get_pkt_rgb_pt(f32, f32, f32);

L *__th_get_gamultilight_pt(s32 n) {
    L *l;

    if (thLightPacketCount >= 0x4B0) {
        scePrintf(D_003FD910, 0x4B0);
        return thLightPackets;
    }
    l = &thLightPackets[thLightPacketCount++];
    l->unk0 = njCnkGaMultiLightRangeNear[n];
    l->unk4 = njCnkGaMultiLightRangeFar[n];
    if (njCnkGaMultiLightSpecular[n + 1] != 0) {
        l->unk8 = njCnkGaMultiLightSpecularIntensity[n + 1];
    } else {
        l->unk8 = 0;
    }
    l->color = __th_get_pkt_rgb_pt(njCnkGaMultiLightColorR[n + 1], njCnkGaMultiLightColorG[n + 1], njCnkGaMultiLightColorB[n + 1]);
    l->pos.x = thGaLightPos[n].x;
    l->pos.y = thGaLightPos[n].y;
    l->pos.z = thGaLightPos[n].z;
    return l;
}
