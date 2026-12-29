/*
 * The debug texture page.
 */
#include "common.h"
#include "field_debug.h"
#include "slots.h"

typedef struct {
    s32 type;
    s32 depth;
    u8 pad8[4];
    u32 width;
    u32 height;
    s32 size;
    s32 flags;
    s32 surface; /* addresses of the surface, its palette and its mipmaps */
    s32 palette;
    s32 pixels;
    u16 count;
    u8 pad2A[2];
} Surface;

typedef struct {
    s32 globalIndex; /* -1: not loaded */
    s32 bank;
    u8 pad8[8];
    s32 address;
    u8 pad14[4];
    Surface surface;
} TextureInfo;

typedef struct {
    f32 x, y, z;
    f32 u, v;
    u32 color;
} Vertex;

extern s32 gDebugTextureCursor;
extern s32 gDebugTextureCursorLine;
extern s32 gDebugTextureIndex; /* the texture shown */

/* shows a texture's record and the texture itself in the corner of the screen */
void DebugTexturePage(void) {
    s32 count = *(*((s32 **) 0x1020C0)); /* the number of textures */
    TextureInfo *textures = *(*((TextureInfo ***) 0x1020BC));
    TextureInfo *texture;
    Surface *surface;
    if (gFieldPad->held & PAD_Y) {
        gDebugTextureCursor = 0;
        gDebugTextureCursorLine = 0;
        if (gFieldPad->pressed & PAD_LEFT) {
            gDebugTextureIndex -= 1;
        }
        if (gFieldPad->pressed & PAD_RIGHT) {
            gDebugTextureIndex += 1;
        }
        if (gDebugTextureIndex < 0) {
            gDebugTextureIndex = 0;
        }
        if (gDebugTextureIndex >= count) {
            gDebugTextureIndex = count - 1;
        }
    }
    texture = &textures[gDebugTextureIndex];
    surface = &texture->surface;
    njPrintC(0x20003, STR_0023F0B8);
    njPrintC((gDebugTextureCursorLine + 5) | 0x10000, STR_0023F0C0);
    njPrint(0x20005, STR_0023F0C8, gDebugTextureIndex);
    njPrint(0x20006, STR_0023F0D8, texture->globalIndex);
    njPrint(0x20007, STR_0023F0E8, texture->bank);
    njPrint(0x20008, STR_0023F0F8, texture->address);
    njPrint(0x20009, STR_0023F108, surface->width);
    njPrint(0x2000A, STR_0023F120, surface->height);
    njPrint(0x2000B, STR_0023F138, texture->surface.count);
    njPrint(0x2000C, STR_0023F148, texture->surface.type);
    njPrint(0x2000D, STR_0023F158, surface->depth);
    njPrint(0x2000E, STR_0023F168, surface->size);
    njPrint(0x2000F, STR_0023F178, surface->flags);
    njPrint(0x20010, STR_0023F188, surface->surface);
    njPrint(0x20011, STR_0023F198, surface->palette);
    njPrint(0x20012, STR_0023F1A8, surface->pixels);
    if (texture->globalIndex != 0xFFFFFFFF) {
        Vertex quad[4];
        quad[3].color = 0xFFFFFFFF;
        quad[2].color = 0xFFFFFFFF;
        quad[1].color = 0xFFFFFFFF;
        quad[0].color = 0xFFFFFFFF;
        quad[0].z = quad[1].z = quad[2].z = quad[3].z = 1.1f;
        quad[0].u = 0;
        quad[0].v = 0;
        quad[1].u = 0;
        quad[1].v = 1.0f;
        quad[2].u = 1.0f;
        quad[2].v = 0;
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
        (*((void (**)(Vertex *, s32, s32, s32)) njDrawTextureSlot))(quad, 4, texture->globalIndex, 1);
    }
}
