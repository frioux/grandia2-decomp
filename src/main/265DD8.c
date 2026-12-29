#include "common.h"

typedef struct {
    f32 r, g, b;
} C;
extern s32 thColorPacketCount;
extern C thColorPackets[];
extern char D_003FD968[];
extern void scePrintf(char *, ...);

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

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    s32 count;
    void *lights[7];
    void *color;
    void *ambient;
    f32 scale;
    Vec direction;
    void *extra;
} Packet;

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
extern f32 njCnkGaMultiLightColorR[], njCnkGaMultiLightColorG[], njCnkGaMultiLightColorB[];
extern Vec njCnkGaMultiLightViewVector;
extern u8 thZeroColor[];
extern char D_003FD9A0[];
void *__th_get_gamultilight_pt(s32);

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

typedef struct {
    f32 unk0;
    f32 color[3];
    u8 pad10[0xC];
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
} Light;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    void *color;
    f32 unk10;
    f32 unk14;
    f32 unk18;
} LightPacket;

extern s32 thLightPacketCount;
extern LightPacket thLightPackets[];
extern Light njCnkMultiLights[];
extern Light njCnkSimpleMultiLights[];
extern char D_003FD9F0[];

LightPacket *__th_get_multilight1_pt(s32 index, s32 kind) {
    LightPacket *packet;

    if (thLightPacketCount >= 0x4B0) {
        scePrintf(D_003FD9F0, 0x4B0);
        return thLightPackets;
    }
    packet = &thLightPackets[thLightPacketCount++];
    if (kind == 0x20) {
        packet->unk0 = njCnkMultiLights[index].unk28;
        packet->unk4 = njCnkMultiLights[index].unk2C;
        packet->color = __th_get_pkt_rgb_pt(njCnkMultiLights[index].color[0], njCnkMultiLights[index].color[1],
                                            njCnkMultiLights[index].color[2]);
        packet->unk10 = njCnkMultiLights[index].unk1C;
        packet->unk14 = njCnkMultiLights[index].unk20;
        packet->unk18 = njCnkMultiLights[index].unk24;
    } else {
        packet->unk0 = njCnkSimpleMultiLights[index].unk28;
        packet->unk4 = njCnkSimpleMultiLights[index].unk2C;
        packet->color = __th_get_pkt_rgb_pt(njCnkSimpleMultiLights[index].color[0], njCnkSimpleMultiLights[index].color[1],
                                            njCnkSimpleMultiLights[index].color[2]);
        packet->unk10 = njCnkSimpleMultiLights[index].unk1C;
        packet->unk14 = njCnkSimpleMultiLights[index].unk20;
        packet->unk18 = njCnkSimpleMultiLights[index].unk24;
    }
    packet->unk8 = 1.0f;
    return packet;
}
