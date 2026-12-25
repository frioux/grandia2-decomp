#include "common.h"
#include "field_draw.h"

extern MovingWindow *D_0023848C;
extern NJS_TEXANIM D_00238370[];
extern NJS_TEXLIST D_002397D0;
extern NJS_TEXLIST D_002397D8;
extern NJS_TEXANIM D_00241DF0;
extern s32 D_00246BC8;
extern void func_001C3E78(void);
extern void func_001C39D8(void);

void func_001C48C8(void) {
    NJS_SPRITE sprite;
    MovingWindow *panel = D_0023848C;
    s32 i;

    sprite.tlist = &D_002397D8;
    sprite.tanim = D_00238370;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.p.z = 0.0f;
    sprite.sy = 1.0f;
    func_001C3E78();
    func_001C39D8();
    D_00238370[6].texid = 15;
    for (i = 0; i < 3; i++) {
        sprite.p.x = panel->window.x + 24.0f;
        sprite.p.y = panel->window.y + i * 24;
        DrawSprite2D(&sprite, 6, -16.0f, 0x22);
        D_00238370[6].texid++;
    }
    sprite.sx = 0.75f;
    sprite.sy = 0.75f;
    sprite.p.x = panel->window.x;
    sprite.tlist = &D_002397D0;
    sprite.tanim = &D_00241DF0;
    sprite.p.y = panel->window.y + D_00246BC8 * 24;
    DrawSprite2D(&sprite, 5, -16.0f, 0x22);
}
