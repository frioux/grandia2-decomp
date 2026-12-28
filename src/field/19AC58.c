/* The two identical arms are what the disc has: it loads the cursor
 * after the flag test and keeps the x store ahead of the modulus. */
#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    u8 pad0[8];
    NJS_POINT3 position;
} Pose;

typedef struct {
    s32 mode;
    s32 member[4];
    Pose *pose[4];
} Screen;

extern s8 D_0023718E; /* cursor */
extern s32 D_00239814;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM D_002410B8[];

s32 EvtScnrFlagGet(s32 flag);

void PartyPickDrawCursor(Screen *screen) {
    NJS_SPRITE sprite;
    NJS_POINT2 point;
    s32 who;

    who = screen->member[D_0023718E];
    sprite.tlist = &gMenuTexList;
    sprite.tanim = D_002410B8;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    if (who != 0xFF) {
        Pose *pose = screen->pose[D_0023718E];

        if (pose != 0) {
            if (EvtScnrFlagGet(0x8F4) != 0 && D_0023718E == 0) {
                sprite.p.x = pose->position.x + 16.0f;
            } else {
                sprite.p.x = pose->position.x + 16.0f;
            }
            sprite.p.y = pose->position.y + 200.0f + njRoundOff(
                                                              fabsf((f32)((D_00239814 % 72) / 3) - 12.0f));
            sprite.p.z = pose->position.z;
        }
    }
    ScreenUnscalePoint(0, &sprite, &point);
    sprite.p.x = point.x;
    sprite.p.y = point.y;
    if (EvtScnrFlagGet(0x8F4) != 0 && D_0023718E == 0) {
        sprite.ang = 0;
        sprite.p.x -= 32.0f;
        DrawSprite2D(&sprite, 1, -2.1f, 0x21);
    } else {
        sprite.ang = 0x4000;
        DrawSprite2D(&sprite, 0, -2.1f, 0x21);
    }
}
