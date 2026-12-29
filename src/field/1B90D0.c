#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    u8 face; /* 0xFF: none */
    u8 state; /* 1: shown; 2: going; 0xFF: none */
    u8 place; /* high digit: where on the screen */
    u8 unk3;
    u8 blink;
    u8 boxBlink;
    u16 length;
} Speaker;

typedef struct {
    NJS_TEXANIM anim[2];
} SpeakerAnims;

typedef struct {
    f32 a;
    f32 r;
    f32 g;
    f32 b;
} Argb;

#define njSetConstantMaterialFn (*(void (**)(Argb *))njSetConstantMaterialSlot)

extern Speaker gMsgPortraits[3];
extern SpeakerAnims gMsgPortraitAnims;
extern NJS_TEXANIM gMsgUiPartsAnim[];
extern NJS_TEXLIST msgFaceTexList;
extern NJS_TEXLIST gMsgTexList;
extern NJS_TEXLIST gTextTexList;

/* draws each speaker's face and the name box under it */
void MsgDrawPortraits(void) {
    NJS_SPRITE sprite;
    SpeakerAnims anims = gMsgPortraitAnims;
    Argb argb;
    s32 i;
    s32 width;

    argb.a = 1.0f;
    argb.b = 1.0f;
    argb.g = 1.0f;
    argb.r = 1.0f;
    njSetConstantMaterialFn(&argb);
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    for (i = 0; i < 3; i++) {
        if (gMsgPortraits[i].state == 0xFF) {
            continue;
        }
        if (gMsgPortraits[i].state == 1) {
            sprite.tanim = anims.anim;
            switch (gMsgPortraits[i].place >> 4) {
            case 0:
                sprite.p.x = 40.0f;
                sprite.p.y = 220.0f;
                break;
            case 1:
                sprite.p.x = 480.0f;
                sprite.p.y = 220.0f;
                break;
            case 2:
                sprite.p.x = 40.0f;
                sprite.p.y = 96.0f;
                break;
            case 3:
                sprite.p.x = 480.0f;
                sprite.p.y = 64.0f;
                break;
            case 4:
                sprite.p.x = 272.0f;
                sprite.p.y = 220.0f;
                break;
            }
            if (gMsgPortraits[i].face != 0xFF) {
                sprite.tlist = &msgFaceTexList;
                if (gMsgPortraits[i].blink & 1) {
                    gMsgPortraits[i].blink++;
                }
                gMsgPortraits[i].blink &= 3;
                if (gMsgPortraits[i].blink == 2) {
                    anims.anim[0].texid = i * 2 + 1;
                } else {
                    anims.anim[0].texid = i * 2;
                }
                DrawSprite2D(&sprite, 0, -1.2f, 0x22);
            }
            if (gMsgPortraits[i].length != 0 && gMsgPortraits[i].place == 0 && gMsgPortraits[i].unk3 == 0) {
                sprite.tlist = &gTextTexList;
                sprite.p.y += 103.0f;
                if (gMsgPortraits[i].boxBlink & 1) {
                    gMsgPortraits[i].boxBlink++;
                }
                gMsgPortraits[i].boxBlink &= 3;
                if (gMsgPortraits[i].boxBlink == 2) {
                    anims.anim[1].texid = 5;
                } else {
                    anims.anim[1].texid = 4;
                }
                DrawSprite2D(&sprite, 1, -1.1f, 0x22);
                sprite.tlist = &gMsgTexList;
                sprite.tanim = gMsgUiPartsAnim;
                sprite.p.x = 16.0f;
                sprite.p.y -= 4.0f;
                if (gMsgPortraits[i].length < 8) {
                    width = 0x60;
                } else {
                    width = gMsgPortraits[i].length * 12;
                }
                DrawSprite2D(&sprite, 4, -1.11f, 0x22);
                width += 0x30;
                sprite.p.x += width - 0x20;
                DrawSprite2D(&sprite, 6, -1.11f, 0x22);
                sprite.p.x -= 32.0f;
                width = width - 48.0f;
                for (width -= 0x20; width > 0; width -= 12) {
                    DrawSprite2D(&sprite, 5, -1.12f, 0x22);
                    sprite.p.x -= 12.0f;
                }
            }
        }
        if (gMsgPortraits[i].state == 2) {
            gMsgPortraits[i].state = 0xFF;
        }
    }
}
