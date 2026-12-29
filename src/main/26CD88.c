#include "common.h"

typedef struct {
    f32 v[7];
} E;
extern s32 thScreenPacketCount;
extern E thScreenPackets[];
extern f32 njAspectX;
extern f32 njAspectY;
extern f32 njCameraScreenX;
extern f32 njCameraScreenY;
extern f32 njScreen[];
extern char D_003FE020[];
extern void scePrintf(const char *);

E *__th_get_pkt_screen_idx(void) {
    E *e = thScreenPackets;
    s32 i;
    E **slot; /* the odd return is needed to match */
    for (i = 0; i < thScreenPacketCount; i++, e++) {
        if (e->v[0] == njAspectX && e->v[1] == njAspectY && e->v[2] == njCameraScreenX && e->v[3] == njCameraScreenY
            && e->v[4] == njScreen[0] && e->v[5] == njScreen[3] && e->v[6] == njScreen[4]) {
            return e;
        }
    }
    if (thScreenPacketCount + 1 >= 0xA) {
        scePrintf(D_003FE020);
        for (;;) {
        }
    }
    i = thScreenPacketCount++;
    e = &thScreenPackets[i];
    e->v[0] = njAspectX;
    e->v[1] = njAspectY;
    e->v[2] = njCameraScreenX;
    e->v[3] = njCameraScreenY;
    e->v[4] = njScreen[0];
    e->v[5] = njScreen[3];
    e->v[6] = njScreen[4];
    return *(slot = &e);
}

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
    if (thEasyLightPacketCount >= 20) {
        scePrintf(D_003FE058);
        return thEasyLightPackets;
    }
    i = thEasyLightPacketCount++;
    source = &thEasyLightPackets[i];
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
