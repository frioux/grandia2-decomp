#include "common.h"
#include "field_draw.h"
#include "slots.h"

extern u16 D_0018F074;       /* animation timer */
extern NJS_TEXANIM D_0018C180[];

/* draws the two animated markers, four frames of six ticks each */
void TitleDrawMarkers(NJS_SPRITE *sprite) {
    s32 u = (D_0018F074 >> 2) * 0x18;
    s32 last;

    D_0018C180[11].u1 = u + 0x50;
    D_0018C180[12].u1 = u + 0x5C;
    last = u + 0x68;
    D_0018C180[11].u2 = u + 0x5C;
    D_0018C180[12].u2 = last;
    sprite->p.x -= 32.0f;
    njDrawSprite2D(sprite, 11, -16.0f, 0x21);
    sprite->p.x += 186.0f;
    sprite->p.y += 2.0f;
    njDrawSprite2D(sprite, 12, -16.0f, 0x21);
    sprite->p.x -= 154.0f;
    sprite->p.y -= 2.0f;
    D_0018F074++;
    if ((D_0018F074 & 0xFFFC) > 0x18) {
        D_0018F074 = 0;
    }
}
