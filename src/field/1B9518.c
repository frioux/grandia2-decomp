#include "common.h"
#include "field_draw.h"

typedef struct {
    f32 x;
    f32 y;
    s16 unk8;
    s16 side; /* -1: no icon; 0: above; 1: to the right */
} MemberPlace;

typedef struct {
    s32 value;
    s32 digits;
    s32 padding;
    f32 pri;
    s32 color;
    s32 wide;
    s32 suffix;
} Number;

typedef struct {
    NJS_TEXANIM anim[2];
} FaceAnims;

extern FaceAnims gMenuMemberFaceAnims;
extern NJS_TEXANIM gMenuSmallLabelAnim[];
extern NJS_TEXANIM gMenuMemberLabelAnim[];
extern NJS_TEXLIST msgFaceTexList;
extern NJS_TEXLIST gMsgTexList;
extern NJS_TEXLIST gMenuTexList;
extern s32 EvtScnrFlagGet(u16 flag);
extern void MenuDrawNumberEx(NJS_SPRITE *sprite, Number *number);

/* a member's face, level and state at one place on the screen */
void MenuDrawMemberFace(MemberPlace *place, s32 state, s32 member, s32 level) {
    NJS_SPRITE sprite;
    FaceAnims anims = gMenuMemberFaceAnims;
    Number number;

    sprite.tlist = &msgFaceTexList;
    sprite.tanim = anims.anim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    if (EvtScnrFlagGet(0x8DF)) {
        state = 0;
    }
    anims.anim[0].texid = member;
    sprite.p.x = place->x;
    sprite.p.y = place->y;
    DrawSprite2D(&sprite, 0, -16.0f, 0x22);
    sprite.tlist = &gMsgTexList;
    sprite.tanim = anims.anim;
    sprite.p.x = place->x;
    sprite.p.y = place->y + 72.0f;
    DrawSprite2D(&sprite, 1, -16.0f, 0x22);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuSmallLabelAnim;
    sprite.p.x = place->x + 4.0f;
    sprite.p.y = place->y + 80.0f;
    DrawSprite2D(&sprite, 5, -15.9f, 0x22);
    sprite.p.x += 64.0f;
    sprite.p.y -= 8.0f;
    number.value = level;
    number.pri = -15.8f;
    number.digits = 2;
    number.wide = 2;
    number.padding = 1;
    number.color = 0;
    number.suffix = 0;
    MenuDrawNumberEx(&sprite, &number);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuMemberLabelAnim;
    switch (place->side) {
    case 0:
        sprite.p.x = place->x;
        sprite.p.y = place->y - 48.0f;
        break;
    case 1:
        sprite.p.x = place->x + 104.0f;
        sprite.p.y = place->y;
        break;
    case -1:
        return;
    }
    if (state >= 7) {
        DrawSprite2D(&sprite, state, -16.0f, 0x22);
    } else {
        DrawSprite2D(&sprite, state, -16.0f, 0x22);
    }
}
