/* score 1502: the disc recomputes the light entry address for each group of fields and keeps the base and offset in saved registers. */
#include "common.h"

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
} Packet;

extern s32 thLightPacketCount;
extern Packet thLightPackets[];
extern Light njCnkMultiLights[];
extern Light njCnkSimpleMultiLights[];
extern char D_003FD9F0[];
void scePrintf(const char *, ...);
void *__th_get_pkt_rgb_pt(f32, f32, f32);

Packet *__th_get_multilight1_pt(s32 index, s32 kind) {
    Packet *packet;
    Light *table;

    if (thLightPacketCount >= 0x4B0) {
        scePrintf(D_003FD9F0, 0x4B0);
        return thLightPackets;
    }
    packet = &thLightPackets[thLightPacketCount++];
    {
        Light *l = kind == 0x20 ? &njCnkMultiLights[index] : &njCnkSimpleMultiLights[index];
        packet->color = __th_get_pkt_rgb_pt(l->color[0], l->color[1], l->color[2]);
        packet->unk4 = l->unk2C;
        packet->unk0 = l->unk28;
        packet->unk10 = l->unk1C;
        packet->unk14 = l->unk20;
        { s32 tmp_ = l->unk24; packet->unk18 = tmp_; }
    }
    packet->unk8 = 1.0f;
    return packet;
}
