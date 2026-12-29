#include "common.h"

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

typedef struct {
    s32 flags;
    f32 color[3];
    u8 pad10[0x20];
} Light;

extern s32 thLightSetPacketCount;
extern Packet thLightSetPackets[];
extern s32 njCnkEasyMultiLightNum;
extern f32 njCnkEasyMultiAmbientR, njCnkEasyMultiAmbientG, njCnkEasyMultiAmbientB;
extern f32 njCnkEasyMultiLightViewVecX, njCnkEasyMultiLightViewVecY, njCnkEasyMultiLightViewVecZ;
extern Light njCnkMultiLights[];
extern s32 njCnkSimpleMultiLightNum;
extern f32 njCnkSimpleMultiAmbientR, njCnkSimpleMultiAmbientG, njCnkSimpleMultiAmbientB;
extern f32 njCnkSimpleMultiLightViewVecX, njCnkSimpleMultiLightViewVecY, njCnkSimpleMultiLightViewVecZ;
extern Light njCnkSimpleMultiLights[];
extern u8 thZeroColor[];
extern char D_003FDA50[];
void scePrintf(const char *, ...);
void *__th_get_multilight1_pt(s32, s32);
void *__th_get_pkt_rgb_pt(f32, f32, f32);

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
