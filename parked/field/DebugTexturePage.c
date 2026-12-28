/* PARKED at score 650: parked: stores of the quad are in another order, and some registers */
#include "common.h"
#include "field_debug.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[4];
    u32 width;
    u32 height;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    u16 unk28;
    u8 pad2A[2];
} Surface;

typedef struct {
    s32 id; /* -1: not loaded */
    s32 unk4;
    u8 pad8[8];
    s32 unk10;
    u8 pad14[4];
    Surface surface;
} TextureInfo;

typedef struct {
    f32 x, y, z;
    f32 u, v;
    u32 color;
} Vertex;

extern s32 D_00236BF8;
extern s32 D_00236BFC;
extern s32 D_00236C00; /* the texture shown */

/* shows a texture's record and the texture itself in the corner of the screen */
void DebugTexturePage(void) {
    s32 count = *(*((s32 **) 0x1020C0));
    TextureInfo *textures = *(*((TextureInfo ***) 0x1020BC));
    TextureInfo *texture;
    Surface *surface;
    if (gFieldPad->held & 0x200) {
        D_00236BF8 = 0;
        D_00236BFC = 0;
        if (gFieldPad->pressed & 0x40) {
            D_00236C00 -= 1;
        }
        if (gFieldPad->pressed & 0x80) {
            D_00236C00 += 1;
        }
        if (D_00236C00 < 0) {
            D_00236C00 = 0;
        }
        if (D_00236C00 >= count) {
            D_00236C00 = count - 1;
        }
    }
    texture = &textures[D_00236C00];
    surface = &texture->surface;
    (*((void (**)(s32, const char *)) 0x100818))(0x20003, STR_0023F0B8);
    (*((void (**)(s32, const char *)) 0x100818))((D_00236BFC + 5) | 0x10000, STR_0023F0C0);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20005, STR_0023F0C8, D_00236C00);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20006, STR_0023F0D8, texture->id);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20007, STR_0023F0E8, texture->unk4);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20008, STR_0023F0F8, texture->unk10);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20009, STR_0023F108, surface->width);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x2000A, STR_0023F120, surface->height);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x2000B, STR_0023F138, texture->surface.unk28);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x2000C, STR_0023F148, texture->surface.unk0);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x2000D, STR_0023F158, surface->unk4);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x2000E, STR_0023F168, surface->unk14);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x2000F, STR_0023F178, surface->unk18);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20010, STR_0023F188, surface->unk1C);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20011, STR_0023F198, surface->unk20);
    (*((void (**)()) 0x100810))(0x20012, STR_0023F1A8);
    if (texture->id != (-1)) {
        Vertex quad[4];
        quad[0].color = 0xFFFFFFFF;
        quad[3].color = 0xFFFFFFFF;
        quad[2].color = 0xFFFFFFFF;
        do {
        }
        while (0);
        quad[1].color = 0xFFFFFFFF;
        quad[0].u = 0;
        quad[0].z = 1.1f;
        quad[0].v = 0;
        quad[1].u = 0;
        quad[1].z = 1.1f;
        quad[1].v = 1.0f;
        quad[2].z = 1.1f;
        quad[2].u = 1.0f;
        quad[2].v = 0;
        quad[3].z = 1.1f;
        quad[3].u = 1.0f;
        quad[3].v = 1.0f;
        quad[0].x = 608.0f - surface->width;
        quad[0].y = 448.0f - surface->height;
        quad[1].x = 608.0f - surface->width;
        quad[1].y = 448.0f;
        quad[2].x = 608.0f;
        quad[2].y = 448.0f - surface->height;
        quad[3].x = 608.0f;
        quad[3].y = 448.0f;
        (*((void (**)(Vertex *, s32, s32, s32)) 0x10061C))(quad, 4, texture->id, 1);
    }
}
