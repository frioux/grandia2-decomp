#include "common.h"
#include "field_draw.h"

extern NJS_SPRITE gLogoSprite;
extern u8 gLogoTexList[];
extern NJS_TEXANIM gLogoTexAnim[];

void LogoDraw(s8 unused) {
    NJS_SPRITE *sprite = &gLogoSprite;

    sprite->p.x = 0.0f;
    sprite->p.y = 0.0f;
    sprite->sx = 1.0f;
    sprite->sy = 1.0f;
    sprite->ang = 0;
    sprite->tlist = (NJS_TEXLIST *)gLogoTexList;
    sprite->tanim = gLogoTexAnim;
    njDrawSprite2D(sprite, 0, -1500.0f, 0x21);
}
