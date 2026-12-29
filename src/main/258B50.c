#include "common.h"

extern char D_003FC3B8[];
extern void scePrintf(const char *, ...);
extern char D_003FC3D0[];

void njDrawShapeMotion(void) {
    scePrintf(D_003FC3B8);
}

void njDrawShapeMotionLink(void) {
    scePrintf(D_003FC3D0);
}

typedef struct {
    u8 pad[0x10];
    s16 tex;
    u8 pad12[2];
} SpriteItem;
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 tex;
} SpriteTexture;
typedef struct {
    SpriteTexture *textures;
    s32 count;
} SpriteTextureList;
typedef struct {
    s32 unk0[6];
    SpriteTextureList *list;
    SpriteItem *items;
} Sprite;
typedef struct {
    Sprite *sprite;
    f32 z;
    u32 attr;
} SpriteEntry;
extern void __th_PolygonEntry(s32, s32, SpriteEntry *, s32, s32);
extern char D_003FC3E8[];

void njDrawSprite2D(Sprite *sprite, s32 i, u32 attr, f32 z) {
    SpriteEntry p;
    SpriteItem *item = sprite->items + i;
    s32 n = item->tex;
    s32 tex = sprite->list->textures[n].tex;

    if (tex == 0) {
        scePrintf(D_003FC3E8, n, sprite->list->count, sprite->list->textures[n].unk0);
        for (;;) {
        }
    }
    p.sprite = sprite;
    p.attr = attr;
    p.z = z;
    __th_PolygonEntry(tex, 6, &p, i, (attr & 0x20) ? 2 : 0);
}
