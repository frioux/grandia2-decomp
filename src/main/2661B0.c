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

extern s32 D_0084DFC0;
extern Packet D_0084DFC8[];
extern s32 D_002E7380;
extern f32 D_002E7384, D_002E7388, D_002E738C;
extern f32 D_002E739C, D_002E73A0, D_002E73A4;
extern Light njCnkMultiLights[];
extern s32 D_002E7204;
extern f32 D_002E7208, D_002E720C, D_002E7210;
extern f32 D_002E7220, D_002E7224, D_002E7228;
extern Light njCnkGaLights[];
extern u8 D_002E7108[];
extern char D_003FDA50[];
void scePrintf(const char *, ...);
void *__th_get_multilight1_pt(s32, s32);
void *__th_get_pkt_rgb_pt(f32, f32, f32);

Packet *__th_get_pkt_light_em_pt(s32 kind) {
    Packet *packet;
    s32 i;

    if (D_0084DFC0 >= 0x1F4) {
        scePrintf(D_003FDA50, 0x1F4, kind);
        return D_0084DFC8;
    }
    packet = &D_0084DFC8[D_0084DFC0++];
    packet->count = 0;
    if (kind == 0x20) {
        for (i = 2; i <= D_002E7380; i++) {
            if (njCnkMultiLights[i].flags & 1) {
                void *light = __th_get_multilight1_pt(i, kind);
                packet->lights[packet->count++] = light;
            }
        }
        packet->color = __th_get_pkt_rgb_pt(D_002E7384, D_002E7388, D_002E738C);
        if (njCnkMultiLights[1].flags & 1) {
            packet->ambient = __th_get_pkt_rgb_pt(njCnkMultiLights[1].color[0], njCnkMultiLights[1].color[1], njCnkMultiLights[1].color[2]);
            packet->scale = 0.65f;
        } else {
            packet->scale = 0.0f;
            packet->ambient = D_002E7108;
        }
        packet->direction.x = D_002E739C;
        packet->direction.y = D_002E73A0;
        packet->direction.z = D_002E73A4;
    } else {
        for (i = 2; i <= D_002E7204; i++) {
            if (njCnkGaLights[i].flags == 1) {
                void *light = __th_get_multilight1_pt(i, kind);
                packet->lights[packet->count++] = light;
            }
        }
        packet->color = __th_get_pkt_rgb_pt(D_002E7208, D_002E720C, D_002E7210);
        if (njCnkGaLights[1].flags == 1) {
            packet->ambient = __th_get_pkt_rgb_pt(njCnkGaLights[1].color[0], njCnkGaLights[1].color[1], njCnkGaLights[1].color[2]);
        } else {
            packet->ambient = D_002E7108;
        }
        packet->direction.x = D_002E7220;
        packet->direction.y = D_002E7224;
        packet->direction.z = D_002E7228;
    }
    packet->extra = D_002E7108;
    return packet;
}
