/* The two identical arms are what the disc has: it loads the cursor
 * after the flag test and keeps the x store ahead of the modulus. */
#include "common.h"
#include "field_draw.h"
#include "slots.h"
#include "field_partypick.h"

extern s8 gPartyPickCursor; /* cursor */
extern s32 gFieldVSyncTotal;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM gMenuPointerAnim[];

s32 EvtScnrFlagGet(s32 flag);

/* draws the pointer over the member, bobbing */
void PartyPickDrawCursor(PartyPickScreen *screen) {
    NJS_SPRITE sprite;
    NJS_POINT2 point;
    s32 who;

    who = screen->member[gPartyPickCursor];
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuPointerAnim;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    if (who != 0xFF) {
        FieldActorModel *model = screen->model[gPartyPickCursor];

        if (model != 0) {
            if (EvtScnrFlagGet(0x8F4) != 0 && gPartyPickCursor == 0) {
                sprite.p.x = model->pos[0] + 16.0f;
            } else {
                sprite.p.x = model->pos[0] + 16.0f;
            }
            sprite.p.y = model->pos[1] + 200.0f + njRoundOff(
                                                              fabsf((f32)((gFieldVSyncTotal % 72) / 3) - 12.0f));
            sprite.p.z = model->pos[2];
        }
    }
    ScreenUnscalePoint(0, &sprite, &point);
    sprite.p.x = point.x;
    sprite.p.y = point.y;
    if (EvtScnrFlagGet(0x8F4) != 0 && gPartyPickCursor == 0) {
        sprite.ang = 0;
        sprite.p.x -= 32.0f;
        DrawSprite2D(&sprite, 1, -2.1f, 0x21);
    } else {
        sprite.ang = 0x4000;
        DrawSprite2D(&sprite, 0, -2.1f, 0x21);
    }
}
