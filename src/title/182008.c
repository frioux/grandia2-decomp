#include "common.h"
#include "field_draw.h"
#include "slots.h"

extern u16 gMarkerTimer;       /* animation timer */
extern NJS_TEXANIM gTitleTexAnims[];

/* draws the two animated markers, four frames of six ticks each */
void TitleDrawMarkers(NJS_SPRITE *sprite) {
    s32 u = (gMarkerTimer >> 2) * 0x18;
    s32 last;

    gTitleTexAnims[11].u1 = u + 0x50;
    gTitleTexAnims[12].u1 = u + 0x5C;
    last = u + 0x68;
    gTitleTexAnims[11].u2 = u + 0x5C;
    gTitleTexAnims[12].u2 = last;
    sprite->p.x -= 32.0f;
    njDrawSprite2D(sprite, 11, -16.0f, 0x21);
    sprite->p.x += 186.0f;
    sprite->p.y += 2.0f;
    njDrawSprite2D(sprite, 12, -16.0f, 0x21);
    sprite->p.x -= 154.0f;
    sprite->p.y -= 2.0f;
    gMarkerTimer++;
    if ((gMarkerTimer & 0xFFFC) > 0x18) {
        gMarkerTimer = 0;
    }
}
