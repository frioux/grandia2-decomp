#include "common.h"
#include "field_draw.h"

typedef struct {
    u16 kind;
    u16 x;
    u16 y;
    s8 bob; /* 0: up and down; 1: side to side */
    s8 unk7;
    u8 unk8[4];
    s8 always;
    u8 unkD;
    s16 event;
    s16 value;
} MapArrow;

typedef struct {
    s32 done[4][6];
    u8 unk60[0x10];
    s32 floor;
    s32 step;
} FieldState;

extern u16 gMsgState;
extern MapArrow gMenuTutorialArrows[8];
extern NJS_TEXANIM gMenuPointerAnim[];
extern NJS_TEXLIST gMenuTexList;
extern FieldState gMenuState;
extern u16 gMenuPage;
extern s32 gMenuFrame;

/* draws the map's arrows, each pointing its way and bobbing */
void MenuDrawTutorialArrows(void) {
    NJS_SPRITE sprite;
    NJS_TEXANIM *anim;
    s32 i;

    if (gMsgState == 0xFFFF) {
        return;
    }
    sprite.tlist = &gMenuTexList;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    sprite.tanim = gMenuPointerAnim;
    for (i = 0; i < 8; i++) {
        if (gMenuTutorialArrows[i].kind == 0xFFFF || gMenuTutorialArrows[i].unk7 == -1) {
            continue;
        }
        if (gMenuPage == 0xFFFF || gMenuTutorialArrows[i].kind == 0) {
            continue;
        }
        if (!gMenuTutorialArrows[i].always) {
            if (gMenuTutorialArrows[i].event != gMenuPage) {
                continue;
            }
            if (gMenuTutorialArrows[i].event == 0x4210) {
                if ((gMenuTutorialArrows[i].value & 0xF) != gMenuState.step / 6 + 1) {
                    continue;
                }
                if (((gMenuTutorialArrows[i].value & 0xF0) >> 4) != gMenuState.floor + 1) {
                    continue;
                }
            }
        }
        if (gMenuTutorialArrows[i].always == 1) {
            if (gMenuState.done[gMenuPage >> 12][gMenuTutorialArrows[i].event] != gMenuTutorialArrows[i].value) {
                continue;
            }
        }
        anim = &gMenuPointerAnim[gMenuTutorialArrows[i].kind];
        sprite.p.x = gMenuTutorialArrows[i].x;
        if (gMenuTutorialArrows[i].bob == 1) {
            sprite.p.x += __builtin_fabsf(gMenuFrame % anim->sx - (anim->sx >> 1));
        }
        sprite.p.y = gMenuTutorialArrows[i].y;
        if (gMenuTutorialArrows[i].bob == 0) {
            sprite.p.y += __builtin_fabsf(gMenuFrame % anim->sy - (anim->sy >> 1));
        }
        switch (gMenuTutorialArrows[i].kind) {
        case 0:
            sprite.ang = 0x4000;
            break;
        case 1:
            sprite.ang = 0;
            break;
        case 2:
            sprite.ang = -0x4000;
            break;
        case 3:
            sprite.ang = 0x8000;
            break;
        }
        DrawSprite2D(&sprite, 0, -2.0f, 0x23);
    }
}
