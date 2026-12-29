/* The renderer: the colour and light packets of a vertex. */
#include "th_render.h"

extern s32 thLightPacketCount;
extern ThLightPacket thLightPackets[];
extern s32 thColorPacketCount;
extern ThColorPacket thColorPackets[];
extern s32 thLightSetPacketCount;
extern ThLightSetPacket thLightSetPackets[];
extern ThColorPacket thZeroColor[];
extern NJS_VECTOR thGaLightPos[];
extern f32 njCnkGaMultiLightRangeNear[], njCnkGaMultiLightRangeFar[], njCnkGaMultiLightSpecularIntensity[];
extern s32 njCnkGaMultiLightSpecular[];
extern f32 njCnkGaMultiLightColorR[], njCnkGaMultiLightColorG[], njCnkGaMultiLightColorB[];
extern s32 njCnkGaMultiLightNum;
extern s32 njCnkGaMultiLightSwitch[];
extern f32 njCnkGaMultiAmbientR, njCnkGaMultiAmbientG, njCnkGaMultiAmbientB;
extern s32 njCnkGaMultiExtraColorSwitch;
extern f32 njCnkGaMultiExtraColorR, njCnkGaMultiExtraColorG, njCnkGaMultiExtraColorB;
extern NJS_VECTOR njCnkGaMultiLightViewVector;
extern NjMultiLight njCnkMultiLights[];
extern NjMultiLight njCnkSimpleMultiLights[];
extern s32 njCnkEasyMultiLightNum;
extern f32 njCnkEasyMultiAmbientR, njCnkEasyMultiAmbientG, njCnkEasyMultiAmbientB;
extern f32 njCnkEasyMultiLightViewVecX, njCnkEasyMultiLightViewVecY, njCnkEasyMultiLightViewVecZ;
extern s32 njCnkSimpleMultiLightNum;
extern f32 njCnkSimpleMultiAmbientR, njCnkSimpleMultiAmbientG, njCnkSimpleMultiAmbientB;
extern f32 njCnkSimpleMultiLightViewVecX, njCnkSimpleMultiLightViewVecY, njCnkSimpleMultiLightViewVecZ;
extern void scePrintf(const char *format, ...);

ThColorPacket *__th_get_pkt_rgb_pt(f32 r, f32 g, f32 b);

/* A GS vertex coordinate: 12 bits of integer and 4 of fraction. */
u16 thFloatToFixed4(f32 x) {
    u16 whole = (s32)x;
    u16 high = whole << 4;

    return high | (s32)((x - whole) * 15.0f);
}

/* A light packet for Ga multi light n + 1. */
ThLightPacket *__th_get_gamultilight_pt(s32 n) {
    ThLightPacket *light;

    if (thLightPacketCount >= 0x4B0) {
        scePrintf(STR_003FD910, 0x4B0);
        return thLightPackets;
    }
    light = &thLightPackets[thLightPacketCount++];
    light->near = njCnkGaMultiLightRangeNear[n];
    light->far = njCnkGaMultiLightRangeFar[n];
    if (njCnkGaMultiLightSpecular[n + 1] != 0) {
        light->specular = njCnkGaMultiLightSpecularIntensity[n + 1];
    } else {
        light->specular = 0;
    }
    light->color = __th_get_pkt_rgb_pt(njCnkGaMultiLightColorR[n + 1], njCnkGaMultiLightColorG[n + 1], njCnkGaMultiLightColorB[n + 1]);
    light->pos.x = thGaLightPos[n].x;
    light->pos.y = thGaLightPos[n].y;
    light->pos.z = thGaLightPos[n].z;
    return light;
}

/* The pooled packet of a colour, adding one if there is none. */
ThColorPacket *__th_get_pkt_rgb_pt(f32 r, f32 g, f32 b) {
    s32 i;
    ThColorPacket *c = thColorPackets;

    for (i = 0; i < thColorPacketCount; i++, c++) {
        if (c->r == r && c->g == g && c->b == b) {
            return c;
        }
    }
    if (thColorPacketCount >= 0x1E) {
        scePrintf(STR_003FD968, 0x1E);
        return thColorPackets;
    }
    c = &thColorPackets[thColorPacketCount++];
    c->r = r;
    c->g = g;
    c->b = b;
    return c;
}

/* The light set of the Ga multi lights as they are now. */
ThLightSetPacket *__th_get_pkt_light_ga_pt(void) {
    ThLightSetPacket *packet;
    s32 i;

    if (thLightSetPacketCount >= 0x1F5) {
        scePrintf(STR_003FD9A0, 0x1F4);
        return thLightSetPackets;
    }
    packet = &thLightSetPackets[thLightSetPacketCount++];
    packet->count = 0;
    for (i = 1; i < njCnkGaMultiLightNum; i++) {
        if (njCnkGaMultiLightSwitch[i] != 0) {
            ThLightPacket *light = __th_get_gamultilight_pt(i - 1);
            packet->lights[packet->count++] = light;
        }
    }
    packet->ambient = __th_get_pkt_rgb_pt(njCnkGaMultiAmbientR, njCnkGaMultiAmbientG, njCnkGaMultiAmbientB);
    if (njCnkGaMultiLightSwitch[0] != 0) {
        packet->parallel = __th_get_pkt_rgb_pt(njCnkGaMultiLightColorR[0], njCnkGaMultiLightColorG[0], njCnkGaMultiLightColorB[0]);
        packet->direction.x = njCnkGaMultiLightViewVector.x;
        packet->direction.y = njCnkGaMultiLightViewVector.y;
        packet->direction.z = njCnkGaMultiLightViewVector.z;
        packet->intensity = 0.65f;
    } else {
        packet->direction.x = 0.0f;
        packet->direction.y = 0.0f;
        packet->parallel = thZeroColor;
        packet->direction.z = 0.0f;
        packet->intensity = 0.0f;
    }
    if (njCnkGaMultiExtraColorSwitch != 0) {
        packet->extra = __th_get_pkt_rgb_pt(njCnkGaMultiExtraColorR, njCnkGaMultiExtraColorG, njCnkGaMultiExtraColorB);
    } else {
        packet->extra = thZeroColor;
    }
    return packet;
}

/* A light packet for one of the easy (kind 0x20) or simple multi lights. */
ThLightPacket *__th_get_multilight1_pt(s32 index, s32 kind) {
    ThLightPacket *packet;

    if (thLightPacketCount >= 0x4B0) {
        scePrintf(STR_003FD9F0, 0x4B0);
        return thLightPackets;
    }
    packet = &thLightPackets[thLightPacketCount++];
    if (kind == 0x20) {
        packet->near = njCnkMultiLights[index].near;
        packet->far = njCnkMultiLights[index].far;
        packet->color = __th_get_pkt_rgb_pt(njCnkMultiLights[index].color[0], njCnkMultiLights[index].color[1],
                                            njCnkMultiLights[index].color[2]);
        packet->pos.x = njCnkMultiLights[index].viewPos.x;
        packet->pos.y = njCnkMultiLights[index].viewPos.y;
        packet->pos.z = njCnkMultiLights[index].viewPos.z;
    } else {
        packet->near = njCnkSimpleMultiLights[index].near;
        packet->far = njCnkSimpleMultiLights[index].far;
        packet->color = __th_get_pkt_rgb_pt(njCnkSimpleMultiLights[index].color[0], njCnkSimpleMultiLights[index].color[1],
                                            njCnkSimpleMultiLights[index].color[2]);
        packet->pos.x = njCnkSimpleMultiLights[index].viewPos.x;
        packet->pos.y = njCnkSimpleMultiLights[index].viewPos.y;
        packet->pos.z = njCnkSimpleMultiLights[index].viewPos.z;
    }
    packet->specular = 1.0f;
    return packet;
}

/* The light set of the easy (kind 0x20) or simple multi lights. */
ThLightSetPacket *__th_get_pkt_light_em_pt(s32 kind) {
    ThLightSetPacket *packet;
    s32 i;

    if (thLightSetPacketCount >= 0x1F4) {
        scePrintf(STR_003FDA50, 0x1F4, kind);
        return thLightSetPackets;
    }
    packet = &thLightSetPackets[thLightSetPacketCount++];
    packet->count = 0;
    if (kind == 0x20) {
        for (i = 2; i <= njCnkEasyMultiLightNum; i++) {
            if (njCnkMultiLights[i].flags & 1) {
                ThLightPacket *light = __th_get_multilight1_pt(i, kind);
                packet->lights[packet->count++] = light;
            }
        }
        packet->ambient = __th_get_pkt_rgb_pt(njCnkEasyMultiAmbientR, njCnkEasyMultiAmbientG, njCnkEasyMultiAmbientB);
        if (njCnkMultiLights[1].flags & 1) {
            packet->parallel = __th_get_pkt_rgb_pt(njCnkMultiLights[1].color[0], njCnkMultiLights[1].color[1], njCnkMultiLights[1].color[2]);
            packet->intensity = 0.65f;
        } else {
            packet->intensity = 0.0f;
            packet->parallel = thZeroColor;
        }
        packet->direction.x = njCnkEasyMultiLightViewVecX;
        packet->direction.y = njCnkEasyMultiLightViewVecY;
        packet->direction.z = njCnkEasyMultiLightViewVecZ;
    } else {
        for (i = 2; i <= njCnkSimpleMultiLightNum; i++) {
            if (njCnkSimpleMultiLights[i].flags == 1) {
                ThLightPacket *light = __th_get_multilight1_pt(i, kind);
                packet->lights[packet->count++] = light;
            }
        }
        packet->ambient = __th_get_pkt_rgb_pt(njCnkSimpleMultiAmbientR, njCnkSimpleMultiAmbientG, njCnkSimpleMultiAmbientB);
        if (njCnkSimpleMultiLights[1].flags == 1) {
            packet->parallel = __th_get_pkt_rgb_pt(njCnkSimpleMultiLights[1].color[0], njCnkSimpleMultiLights[1].color[1], njCnkSimpleMultiLights[1].color[2]);
        } else {
            packet->parallel = thZeroColor;
        }
        packet->direction.x = njCnkSimpleMultiLightViewVecX;
        packet->direction.y = njCnkSimpleMultiLightViewVecY;
        packet->direction.z = njCnkSimpleMultiLightViewVecZ;
    }
    packet->extra = thZeroColor;
    return packet;
}
