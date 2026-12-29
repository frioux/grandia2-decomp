/* score 140: the count of sources is kept in another register when one is added. */
#include "common.h"

typedef struct  {
    f32 color[4];
    f32 dir[3];
    f32 power;
} Source;
extern Source thEasyLightPackets[];
extern s32 thEasyLightPacketCount;
extern f32 njCnkEasyLightColorR;
extern f32 njCnkEasyLightColorG;
extern f32 njCnkEasyLightColorB;
extern f32 njCnkEasyLightX;
extern f32 njCnkEasyLightY;
extern f32 njCnkEasyLightZ;
extern f32 njCnkEasyLightIntensity;
extern f32 njCnkEasyLightAmbientIntensity;
extern f32 njCnkSimpleLightColorR;
extern f32 njCnkSimpleLightColorG;
extern f32 njCnkSimpleLightColorB;
extern f32 njCnkSimpleLightX;
extern f32 njCnkSimpleLightY;
extern f32 njCnkSimpleLightZ;
extern f32 njCnkSimpleLightIntensity;
extern f32 njCnkSimpleLightAmbientIntensity;
extern char D_003FE058[];

void scePrintf();

Source *__th_get_pkt_light_e_idx(s32 kind) {
    Source *source;
    s32 i;
    source = thEasyLightPackets;
    if (kind == 0x16) {
        for (i = 0; i < thEasyLightPacketCount; i++, source++) {
            if ((((((((source->color[0] == njCnkEasyLightX) && (source->color[1] == njCnkEasyLightY)) && (source->color[2] == njCnkEasyLightZ)) && (source->color[3] == njCnkEasyLightIntensity)) && (source->power == njCnkEasyLightAmbientIntensity)) && (source->dir[0] == njCnkEasyLightColorR)) && (source->dir[1] == njCnkEasyLightColorG)) && (source->dir[2] == njCnkEasyLightColorB)) {
                return source;
            }
        }
    } else
        if (kind == 0x1E) {
        for (i = 0; i < thEasyLightPacketCount; i++, source++) {
            if ((((((((source->color[0] == njCnkSimpleLightX) && (source->color[1] == njCnkSimpleLightY)) && (source->color[2] == njCnkSimpleLightZ)) && (source->color[3] == njCnkSimpleLightIntensity)) && (source->power == njCnkSimpleLightAmbientIntensity)) && (source->dir[0] == njCnkSimpleLightColorR)) && (source->dir[1] == njCnkSimpleLightColorG)) && (source->dir[2] == njCnkSimpleLightColorB)) {
                return source;
            }
        }
    }
    i = thEasyLightPacketCount;
    do {
        if (i >= 0x14) {
            scePrintf(D_003FE058, i, 0);
            return thEasyLightPackets;
        }
    }
    while (0);
    source = &thEasyLightPackets[i];
    thEasyLightPacketCount = i + 1;
    do {
    }
    while (0);
    if (kind == 0x16) {
        source->color[0] = njCnkEasyLightX;
        source->color[1] = njCnkEasyLightY;
        source->color[2] = njCnkEasyLightZ;
        source->color[3] = njCnkEasyLightIntensity;
        source->power = njCnkEasyLightAmbientIntensity;
        source->dir[0] = njCnkEasyLightColorR;
        source->dir[1] = njCnkEasyLightColorG;
        source->dir[2] = njCnkEasyLightColorB;
    } else
        if (kind == 0x1E) {
        source->color[0] = njCnkSimpleLightX;
        source->color[1] = njCnkSimpleLightY;
        source->color[2] = njCnkSimpleLightZ;
        source->color[3] = njCnkSimpleLightIntensity;
        source->power = njCnkSimpleLightAmbientIntensity;
        source->dir[0] = njCnkSimpleLightColorR;
        source->dir[1] = njCnkSimpleLightColorG;
        source->dir[2] = njCnkSimpleLightColorB;
    }
    return source;
}
