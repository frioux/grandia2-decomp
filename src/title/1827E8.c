#include "common.h"
#include "field_draw.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    NJS_TEXLIST *tlist;
    s32 *uv;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    f32 unk24;
    s16 unk28;
    f32 unk2C;
    f32 unk30;
    u8 unk34[8];
    s16 unk3C;
    f32 unk40;
    f32 unk44;
    u8 unk48[0x10];
    s32 unk58;
    u8 unk5C[0x14];
    u8 color[4];
} Panel;
extern s32 *gMenuBackgroundUv;
extern Panel *gMenuBackground;
extern NJS_TEXLIST titleCardTexList;

void MenuBackgroundInit(void) {
    s32 *uv = gMenuBackgroundUv;
    f32 depth;
    Panel *panel = gMenuBackground;

    *uv++ = 0;
    *uv++ = 0x8000;
    panel->unk2C = 1.0f;
    *uv++ = 0x80;
    *uv++ = 0x8080;
    *uv++ = 0x80;
    *uv++ = 0x8080;
    *uv++ = 0;
    *uv++ = 0x8000;
    panel->unk0 = 0x40;
    panel->unk2 = 4;
    panel->unk4 = 2;
    panel->unk30 = 1.0f;
    panel->unk6 = 0;
    panel->unk8 = 0;
    panel->tlist = &titleCardTexList;
    panel->uv = gMenuBackgroundUv;
    panel->unk14 = 0;
    panel->unk18 = 0;
    panel->unk1C = 0;
    depth = 256.0f;
    panel->unk20 = 0;
    panel->unk24 = -depth;
    panel->unk28 = 0;
    panel->unk3C = 0;
    panel->unk40 = 320.0f;
    panel->unk44 = 240.0f;
    panel->unk58 = 0x8000A;
    panel->color[0] = panel->color[1] = panel->color[2] = panel->color[3] = 0xFF;
}
