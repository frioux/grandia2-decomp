/* The renderer: the colour and light packets of a vertex. */
#include "ninja.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    u32 color;
    Vec pos;
} LightPacket;

typedef struct {
    f32 r;
    f32 g;
    f32 b;
} C;

typedef struct {
    s32 count;
    void *lights[7];
    void *color;
    void *ambient;
    f32 scale;
    Vec direction;
    void *extra;
} Packet;

extern s32 thLightPacketCount;
extern LightPacket thLightPackets[];
extern f32 njCnkGaMultiLightRangeNear[], njCnkGaMultiLightRangeFar[], njCnkGaMultiLightSpecularIntensity[];
extern s32 njCnkGaMultiLightSpecular[];
extern f32 njCnkGaMultiLightColorR[], njCnkGaMultiLightColorG[], njCnkGaMultiLightColorB[];
extern Vec thGaLightPos[];
extern char D_003FD910[];
extern void scePrintf(const char *format, ...);
extern s32 thColorPacketCount;
extern C thColorPackets[];
extern char D_003FD968[];
extern s32 thLightSetPacketCount;
extern Packet thLightSetPackets[];
extern s32 njCnkGaMultiLightNum;
extern s32 njCnkGaMultiLightSwitch[];
extern f32 njCnkGaMultiAmbientR;
extern f32 njCnkGaMultiAmbientG;
extern f32 njCnkGaMultiAmbientB;
extern s32 njCnkGaMultiExtraColorSwitch;
extern f32 njCnkGaMultiExtraColorR;
extern f32 njCnkGaMultiExtraColorG;
extern f32 njCnkGaMultiExtraColorB;
extern Vec njCnkGaMultiLightViewVector;
extern u8 thZeroColor[];
extern char D_003FD9A0[];
extern NjMultiLight njCnkMultiLights[];
extern NjMultiLight njCnkSimpleMultiLights[];
extern char D_003FD9F0[];
extern s32 njCnkEasyMultiLightNum;
extern f32 njCnkEasyMultiAmbientR, njCnkEasyMultiAmbientG, njCnkEasyMultiAmbientB;
extern f32 njCnkEasyMultiLightViewVecX, njCnkEasyMultiLightViewVecY, njCnkEasyMultiLightViewVecZ;
extern s32 njCnkSimpleMultiLightNum;
extern f32 njCnkSimpleMultiAmbientR, njCnkSimpleMultiAmbientG, njCnkSimpleMultiAmbientB;
extern f32 njCnkSimpleMultiLightViewVecX, njCnkSimpleMultiLightViewVecY, njCnkSimpleMultiLightViewVecZ;
extern char D_003FDA50[];

C *__th_get_pkt_rgb_pt(f32 r, f32 g, f32 b);

u16 thFloatToFixed4(f32 x) {
    u16 i = (s32)x;

    u16 high = i << 4;

    return high | (s32)((x - i) * 15.0f);
}

LightPacket *__th_get_gamultilight_pt(s32 n) {
    LightPacket *l;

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

C *__th_get_pkt_rgb_pt(f32 r, f32 g, f32 b) {
    s32 i;
    C *c = thColorPackets;

    for (i = 0; i < thColorPacketCount; i++, c++) {
        if (c->r == r && c->g == g && c->b == b) {
            return c;
        }
    }
    if (thColorPacketCount >= 0x1E) {
        scePrintf(D_003FD968, 0x1E);
        return thColorPackets;
    }
    c = &thColorPackets[thColorPacketCount++];
    c->r = r;
    c->g = g;
    c->b = b;
    return c;
}

Packet *__th_get_pkt_light_ga_pt(void) {
    Packet *packet;
    s32 i;

    if (thLightSetPacketCount >= 0x1F5) {
        scePrintf(D_003FD9A0, 0x1F4);
        return thLightSetPackets;
    }
    packet = &thLightSetPackets[thLightSetPacketCount++];
    packet->count = 0;
    for (i = 1; i < njCnkGaMultiLightNum; i++) {
        if (njCnkGaMultiLightSwitch[i] != 0) {
            void *light = __th_get_gamultilight_pt(i - 1);
            packet->lights[packet->count++] = light;
        }
    }
    packet->color = (void *)__th_get_pkt_rgb_pt(njCnkGaMultiAmbientR, njCnkGaMultiAmbientG, njCnkGaMultiAmbientB);
    if (njCnkGaMultiLightSwitch[0] != 0) {
        packet->ambient = (void *)__th_get_pkt_rgb_pt(njCnkGaMultiLightColorR[0], njCnkGaMultiLightColorG[0], njCnkGaMultiLightColorB[0]);
        packet->direction.x = njCnkGaMultiLightViewVector.x;
        packet->direction.y = njCnkGaMultiLightViewVector.y;
        packet->direction.z = njCnkGaMultiLightViewVector.z;
        packet->scale = 0.65f;
    } else {
        packet->direction.x = 0.0f;
        packet->direction.y = 0.0f;
        packet->ambient = thZeroColor;
        packet->direction.z = 0.0f;
        packet->scale = 0.0f;
    }
    if (njCnkGaMultiExtraColorSwitch != 0) {
        packet->extra = (void *)__th_get_pkt_rgb_pt(njCnkGaMultiExtraColorR, njCnkGaMultiExtraColorG, njCnkGaMultiExtraColorB);
    } else {
        packet->extra = thZeroColor;
    }
    return packet;
}

LightPacket *__th_get_multilight1_pt(s32 index, s32 kind) {
    LightPacket *packet;

    if (thLightPacketCount >= 0x4B0) {
        scePrintf(D_003FD9F0, 0x4B0);
        return thLightPackets;
    }
    packet = &thLightPackets[thLightPacketCount++];
    if (kind == 0x20) {
        packet->unk0 = njCnkMultiLights[index].near;
        packet->unk4 = njCnkMultiLights[index].far;
        packet->color = __th_get_pkt_rgb_pt(njCnkMultiLights[index].color[0], njCnkMultiLights[index].color[1],
                                            njCnkMultiLights[index].color[2]);
        packet->pos.x = njCnkMultiLights[index].viewPos.x;
        packet->pos.y = njCnkMultiLights[index].viewPos.y;
        packet->pos.z = njCnkMultiLights[index].viewPos.z;
    } else {
        packet->unk0 = njCnkSimpleMultiLights[index].near;
        packet->unk4 = njCnkSimpleMultiLights[index].far;
        packet->color = __th_get_pkt_rgb_pt(njCnkSimpleMultiLights[index].color[0], njCnkSimpleMultiLights[index].color[1],
                                            njCnkSimpleMultiLights[index].color[2]);
        packet->pos.x = njCnkSimpleMultiLights[index].viewPos.x;
        packet->pos.y = njCnkSimpleMultiLights[index].viewPos.y;
        packet->pos.z = njCnkSimpleMultiLights[index].viewPos.z;
    }
    packet->unk8 = 1.0f;
    return packet;
}

Packet *__th_get_pkt_light_em_pt(s32 kind) {
    Packet *packet;
    s32 i;

    if (thLightSetPacketCount >= 0x1F4) {
        scePrintf(D_003FDA50, 0x1F4, kind);
        return thLightSetPackets;
    }
    packet = &thLightSetPackets[thLightSetPacketCount++];
    packet->count = 0;
    if (kind == 0x20) {
        for (i = 2; i <= njCnkEasyMultiLightNum; i++) {
            if (njCnkMultiLights[i].flags & 1) {
                void *light = __th_get_multilight1_pt(i, kind);
                packet->lights[packet->count++] = light;
            }
        }
        packet->color = __th_get_pkt_rgb_pt(njCnkEasyMultiAmbientR, njCnkEasyMultiAmbientG, njCnkEasyMultiAmbientB);
        if (njCnkMultiLights[1].flags & 1) {
            packet->ambient = __th_get_pkt_rgb_pt(njCnkMultiLights[1].color[0], njCnkMultiLights[1].color[1], njCnkMultiLights[1].color[2]);
            packet->scale = 0.65f;
        } else {
            packet->scale = 0.0f;
            packet->ambient = thZeroColor;
        }
        packet->direction.x = njCnkEasyMultiLightViewVecX;
        packet->direction.y = njCnkEasyMultiLightViewVecY;
        packet->direction.z = njCnkEasyMultiLightViewVecZ;
    } else {
        for (i = 2; i <= njCnkSimpleMultiLightNum; i++) {
            if (njCnkSimpleMultiLights[i].flags == 1) {
                void *light = __th_get_multilight1_pt(i, kind);
                packet->lights[packet->count++] = light;
            }
        }
        packet->color = __th_get_pkt_rgb_pt(njCnkSimpleMultiAmbientR, njCnkSimpleMultiAmbientG, njCnkSimpleMultiAmbientB);
        if (njCnkSimpleMultiLights[1].flags == 1) {
            packet->ambient = __th_get_pkt_rgb_pt(njCnkSimpleMultiLights[1].color[0], njCnkSimpleMultiLights[1].color[1], njCnkSimpleMultiLights[1].color[2]);
        } else {
            packet->ambient = thZeroColor;
        }
        packet->direction.x = njCnkSimpleMultiLightViewVecX;
        packet->direction.y = njCnkSimpleMultiLightViewVecY;
        packet->direction.z = njCnkSimpleMultiLightViewVecZ;
    }
    packet->extra = thZeroColor;
    return packet;
}
