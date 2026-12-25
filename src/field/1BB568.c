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

extern u16 D_00236CC0;
extern MapArrow D_002381D0[8];
extern NJS_TEXANIM D_002410B8[];
extern NJS_TEXLIST D_002397D0;
extern FieldState D_002372C0;
extern u16 D_002397EC;
extern s32 D_002378C0;

/* draws the map's arrows, each pointing its way and bobbing */
void func_001BB568(void) {
    NJS_SPRITE sprite;
    NJS_TEXANIM *anim;
    s32 i;

    if (D_00236CC0 == 0xFFFF) {
        return;
    }
    sprite.tlist = &D_002397D0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    sprite.tanim = D_002410B8;
    for (i = 0; i < 8; i++) {
        if (D_002381D0[i].kind == 0xFFFF || D_002381D0[i].unk7 == -1) {
            continue;
        }
        if (D_002397EC == 0xFFFF || D_002381D0[i].kind == 0) {
            continue;
        }
        if (!D_002381D0[i].always) {
            if (D_002381D0[i].event != D_002397EC) {
                continue;
            }
            if (D_002381D0[i].event == 0x4210) {
                if ((D_002381D0[i].value & 0xF) != D_002372C0.step / 6 + 1) {
                    continue;
                }
                if (((D_002381D0[i].value & 0xF0) >> 4) != D_002372C0.floor + 1) {
                    continue;
                }
            }
        }
        if (D_002381D0[i].always == 1) {
            if (D_002372C0.done[D_002397EC >> 12][D_002381D0[i].event] != D_002381D0[i].value) {
                continue;
            }
        }
        anim = &D_002410B8[D_002381D0[i].kind];
        sprite.p.x = D_002381D0[i].x;
        if (D_002381D0[i].bob == 1) {
            sprite.p.x += __builtin_fabsf(D_002378C0 % anim->sx - (anim->sx >> 1));
        }
        sprite.p.y = D_002381D0[i].y;
        if (D_002381D0[i].bob == 0) {
            sprite.p.y += __builtin_fabsf(D_002378C0 % anim->sy - (anim->sy >> 1));
        }
        switch (D_002381D0[i].kind) {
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
