#include "common.h"

typedef struct {
    f32 r, g, b;
} C;
extern s32 D_008459DC;
extern C D_008459E0[];
extern char D_003FD968[];
extern void scePrintf(char *, ...);

C *__th_get_pkt_rgb_pt(f32 r, f32 g, f32 b) {
    s32 i;
    C *c = D_008459E0;

    for (i = 0; i < D_008459DC; i++, c++) {
        if (c->r == r && c->g == g && c->b == b) {
            return c;
        }
    }
    if (D_008459DC >= 0x1E) {
        scePrintf(D_003FD968, 0x1E);
        return D_008459E0;
    }
    c = &D_008459E0[D_008459DC++];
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

extern s32 D_0084DFC0;
extern Packet D_0084DFC8[];
extern s32 D_002E75A8;
extern s32 D_002E7578[];
extern f32 D_002E7518;
extern f32 D_002E751C;
extern f32 D_002E7520;
extern s32 D_002E7524;
extern f32 D_002E7528;
extern f32 D_002E752C;
extern f32 D_002E7530;
extern f32 D_002E75C0[], D_002E75D0[], D_002E75E0[];
extern Vec D_002E7598;
extern u8 D_002E7108[];
extern char D_003FD9A0[];
void *__th_get_gamultilight_pt(s32);

Packet *__th_get_pkt_light_ga_pt(void) {
    Packet *packet;
    s32 i;

    if (D_0084DFC0 >= 0x1F5) {
        scePrintf(D_003FD9A0, 0x1F4);
        return D_0084DFC8;
    }
    packet = &D_0084DFC8[D_0084DFC0++];
    packet->count = 0;
    for (i = 1; i < D_002E75A8; i++) {
        if (D_002E7578[i] != 0) {
            void *light = __th_get_gamultilight_pt(i - 1);
            packet->lights[packet->count++] = light;
        }
    }
    packet->color = (void *)__th_get_pkt_rgb_pt(D_002E7518, D_002E751C, D_002E7520);
    if (D_002E7578[0] != 0) {
        packet->ambient = (void *)__th_get_pkt_rgb_pt(D_002E75C0[0], D_002E75D0[0], D_002E75E0[0]);
        packet->direction.x = D_002E7598.x;
        packet->direction.y = D_002E7598.y;
        packet->direction.z = D_002E7598.z;
        packet->scale = 0.65f;
    } else {
        packet->direction.x = 0.0f;
        packet->direction.y = 0.0f;
        packet->ambient = D_002E7108;
        packet->direction.z = 0.0f;
        packet->scale = 0.0f;
    }
    if (D_002E7524 != 0) {
        packet->extra = (void *)__th_get_pkt_rgb_pt(D_002E7528, D_002E752C, D_002E7530);
    } else {
        packet->extra = D_002E7108;
    }
    return packet;
}
