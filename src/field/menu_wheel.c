/* The menu's wheel of pages and the tutorial that drives it. */
#include "common.h"
#include "field_draw.h"
#include "field_menu.h"
#include "field_msg.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} Corner;

typedef struct {
    f32 offset[8];
} Offsets;

typedef struct {
    f32 m[16];
} Camera;

/* the screen as njSetScreen takes it, after a word */
typedef struct {
    s32 unk0;
    f32 dist;
    f32 w;
    f32 h;
} FieldDisplay;

extern u16 gMenuPage;
extern void MsgPlaySound(s32 sound);
extern void FadeGet(f32 *a, f32 *b);
extern FieldDisplay gFieldDisplay;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM gMenuScreenIconAnim[];
extern NJS_TEXANIM gMenuPointerAnim[];
extern Offsets gMenuTutorialPointerOffsets;
extern volatile s32 gMenuFrame;
extern void *gMenuPackModelChunk;
extern s32 DrawQuadTexture();
/* callers take it to return something */
extern void DrawSpriteScaled(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);

/* closes the wheel */
void MenuWheelClear(void) {
    gMenuWheel.state = 0;
}

/* opens it above the screen, to drop in */
void MenuWheelInit(void) {
    NJS_POINT3 unused;

    unused.x = 0.0f;
    unused.y = 0.0f;
    unused.z = 0.0f;
    gMenuWheel.state = 0x10;
    gMenuWheel.frames = 0;
    gMenuWheel.choice = 0;
    gMenuWheel.page = 0;
    gMenuWheel.x = 320.0f;
    gMenuWheel.y = -120.0f;
    gMenuWheel.base = 0;
    gMenuWheel.turn = 0;
    gMenuWheel.angle = 0;
    gMenuWheel.pulse = -0.025f;
    gMenuWheel.centreX = 320.0f;
    gMenuWheel.centreY = -120.0f;
}

/* other unless page is the named one */
static inline s32 PickUnlessFirst(s32 page, s32 other, s32 zero) {
    return (page != 0) ? (other) : (zero);
}

static inline s32 PickUnlessSecond(s32 page, s32 other, s32 one) {
    return (page != 1) ? (other) : (one);
}

/* the pad on the wheel: left and right turn it, up and down go between its halves,
 * A opens the chosen page */
void MenuTutorialInput(void) {
    if (gMenuWheel.centreY < 160.0f) {
        return;
    }
    if (gMenuWheel.state != 0x10) {
        return;
    }
    if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
        MsgPlaySound(1);
        if (gFieldPad->pressed & PAD_LEFT) {
            s32 turn;

            if (gMenuWheel.choice < 4) {
                s32 next = gMenuWheel.choice + 1;

                if (gMenuWheel.page <= 1) {
                    next = gMenuWheel.choice - 1;
                }
                gMenuWheel.choice = next & 3;
            } else {
                s32 next = gMenuWheel.choice + 1;

                if (gMenuWheel.page <= 1) {
                    next = gMenuWheel.choice - 1;
                }
                gMenuWheel.choice = next | 4;
            }
            turn = gMenuWheel.turn + 0x4000;

            if (gMenuWheel.page <= 1) {
                turn = gMenuWheel.turn - 0x4000;
            }
            gMenuWheel.turn = turn;
        } else {
            s32 turn;

            if (gMenuWheel.choice < 4) {
                s32 next = gMenuWheel.choice - 1;

                if (gMenuWheel.page <= 1) {
                    next = gMenuWheel.choice + 1;
                }
                gMenuWheel.choice = next & 3;
            } else {
                s32 next = gMenuWheel.choice - 1;

                if (gMenuWheel.page <= 1) {
                    next = gMenuWheel.choice + 1;
                }
                gMenuWheel.choice = next | 4;
            }
            turn = gMenuWheel.turn - 0x4000;

            if (gMenuWheel.page <= 1) {
                turn = gMenuWheel.turn + 0x4000;
            }
            gMenuWheel.turn = turn;
        }
        if (gMenuWheel.turn < (-0x10000)) {
            gMenuWheel.turn += 0x10000;
        } else if (gMenuWheel.turn > 0x10000) {
            gMenuWheel.turn -= 0x10000;
        }
    }
    if (gFieldPad->pressed & (PAD_UP | PAD_DOWN)) {
        MsgPlaySound(1);
        if (!(gMenuWheel.page & 1)) {
            if (gFieldPad->pressed & PAD_DOWN) {
                gMenuWheel.choice = PickUnlessFirst(gMenuWheel.page++, gMenuWheel.choice - 4, gMenuWheel.choice + 4);
                gMenuWheel.spin += 8224.0f;
            } else {
                if (gMenuWheel.choice < 4) {
                    gMenuWheel.choice = PickUnlessFirst(gMenuWheel.page, gMenuWheel.choice - 2, gMenuWheel.choice + 2) & 3;
                } else {
                    gMenuWheel.choice = PickUnlessFirst(gMenuWheel.page, gMenuWheel.choice - 2, gMenuWheel.choice + 2) | 4;
                }
                gMenuWheel.page--;
                gMenuWheel.spin += -24544.0f;
            }
        } else {
            if (gFieldPad->pressed & PAD_DOWN) {
                if (gMenuWheel.choice < 4) {
                    gMenuWheel.choice = PickUnlessSecond(gMenuWheel.page, gMenuWheel.choice - 2, gMenuWheel.choice + 2) & 3;
                } else {
                    gMenuWheel.choice = PickUnlessSecond(gMenuWheel.page, gMenuWheel.choice - 2, gMenuWheel.choice + 2) | 4;
                }
                gMenuWheel.page++;
                gMenuWheel.spin += 24544.0f;
            } else {
                gMenuWheel.choice = PickUnlessSecond(gMenuWheel.page--, gMenuWheel.choice + 4, gMenuWheel.choice - 4);
                gMenuWheel.spin += -8224.0f;
            }
        }
        gMenuWheel.page &= 3;
        if (gMenuWheel.spin > 0x10000) {
            gMenuWheel.spin -= 0x10000;
        } else if (gMenuWheel.spin < (-0x10000)) {
            gMenuWheel.spin += 0x10000;
        }
    }
    gMenuWheel.choice &= 7;
    if (gFieldPad->pressed & PAD_A) {
        MsgPlaySound(2);
        switch (gMenuWheel.page) {
            case 0:
                gMenuWheel.base = 0;
                break;
            case 1:
                gMenuWheel.base = 0x2020;
                break;
            case 2:
                gMenuWheel.base = 0x8000;
                break;
            case 3:
                gMenuWheel.base = -0x5FE0;
                break;
        }
        if (gMenuWheel.page < 2) {
            gMenuWheel.angle = gMenuWheel.choice << 14;
        } else {
            gMenuWheel.angle = ((gMenuWheel.choice - 2) & 3) << 14;
        }
        gMenuWheel.turn = 0;
        gMenuWheel.spin = 0;
        gMenuPage = gMenuWheelPages[gMenuWheel.choice] * 0x1000;
    }
}

/* steps the wheel: drops it into view, then eases its angles to rest */
void MenuWheelUpdate(void) {
    MenuWheel *wheel = &gMenuWheel;
    f32 unused;
    f32 fade;

    if (wheel->state != 0) {
        FadeGet(&unused, &fade);
        if (fade == 0.0f) {
            MenuTutorialInput();
        }
    }
    if (wheel->state != 0x10) {
        return;
    }
    if (wheel->frames < 0x10) {
        wheel->centreY = (1.0f - njSin(wheel->frames << 10)) * -240.0f + 160.0f;
        wheel->frames++;
    } else {
        wheel->pulse += 0.0125f;
        wheel->centreY = 160.0f;
        if (wheel->pulse > 0.8f) {
            wheel->pulse = 0.0f;
        }
    }
    if (wheel->turn != 0) {
        if ((u32)(wheel->turn + 0x200) <= 0x400) {
            if (wheel->page < 2) {
                wheel->angle = wheel->choice << 14;
            } else {
                wheel->angle = ((wheel->choice - 2) & 3) << 14;
            }
            wheel->turn = 0;
            if (wheel->spin == 0) {
                wheel->pulse = -0.05f;
            }
        } else if (wheel->turn > 0) {
            if (wheel->turn > 0x1800) {
                wheel->turn -= 0x800;
                wheel->angle += 0x800;
            } else if (wheel->turn > 0x1000) {
                wheel->turn -= 0x600;
                wheel->angle += 0x600;
            } else if (wheel->turn > 0x600) {
                wheel->turn -= 0x400;
                wheel->angle += 0x400;
            } else {
                wheel->turn -= 0x200;
                wheel->angle += 0x200;
            }
        } else {
            if (wheel->turn < -0x1800) {
                wheel->turn += 0x800;
                wheel->angle -= 0x800;
            } else if (wheel->turn < -0x1000) {
                wheel->turn += 0x600;
                wheel->angle -= 0x600;
            } else if (wheel->turn < -0x600) {
                wheel->turn += 0x400;
                wheel->angle -= 0x400;
            } else {
                wheel->turn += 0x200;
                wheel->angle -= 0x200;
            }
        }
    }
    if (wheel->spin != 0) {
        if ((u32)(wheel->spin + 0x200) <= 0x400) {
            switch (wheel->page) {
            case 0:
                wheel->base = 0;
                break;
            case 1:
                wheel->base = 0x2020;
                break;
            case 2:
                wheel->base = 0x8000;
                break;
            case 3:
                wheel->base = -0x5FE0;
                break;
            }
            wheel->spin = 0;
            if (wheel->turn == 0) {
                wheel->pulse = -0.05f;
            }
        } else if (wheel->spin > 0) {
            if (wheel->spin > 0x1800) {
                wheel->spin -= 0x800;
                wheel->base += 0x800;
            } else if (wheel->spin > 0x1000) {
                wheel->spin -= 0x600;
                wheel->base += 0x600;
            } else if (wheel->spin > 0x600) {
                wheel->spin -= 0x400;
                wheel->base += 0x400;
            } else {
                wheel->spin -= 0x200;
                wheel->base += 0x200;
            }
        } else {
            if (wheel->spin < -0x1800) {
                wheel->spin += 0x800;
                wheel->base -= 0x800;
            } else if (wheel->spin < -0x1000) {
                wheel->spin += 0x600;
                wheel->base -= 0x600;
            } else if (wheel->spin < -0x600) {
                wheel->spin += 0x400;
                wheel->base -= 0x400;
            } else {
                wheel->spin += 0x200;
                wheel->base -= 0x200;
            }
        }
    }
}

/* the wheel of menus: the ring of icons with the chosen one enlarged, the
 * tutorial's arrows, the pack in the middle and the pointer to the help text */
void MenuTutorialDraw(void) {
    NJS_POINT2 pos;
    NJS_SCREEN quad;
    Camera camera;
    NJS_SPRITE sprite;
    NJS_POINT3 light;
    NJS_SCREEN window;
    s32 i;
    s32 n;

    quad.dist = gFieldDisplay.dist;
    quad.w = gFieldDisplay.w;
    quad.h = gFieldDisplay.h;
    quad.cx = gMenuWheel.centreX;
    quad.cy = gMenuWheel.centreY + 64.0f;
    DrawQuadTexture(&quad);
    njInitCamera(&camera);
    njSetCameraAngle(&camera, 0x6000);
    ((void (*)(Camera *, f32, f32, f32)) (*(s32 *)njTranslateCameraPositionSlot))(&camera, 0.0f, 0.0f, 16.0f);
    ((void (*)(Camera *, s32)) (*(s32 *)njRotateCameraPositionXSlot))(&camera, (gMenuWheel.base - 0x1010) & 0xFFFF);
    ((void (*)(Camera *, s32)) (*(s32 *)njRotateCameraPositionYSlot))(&camera, gMenuWheel.angle);
    ((void (*)(Camera *, f32, f32, f32)) (*(s32 *)njPointCameraInterestSlot))(&camera, 0.0f, 0.0f, 0.0f);
    if (((gMenuWheel.base - 0x5010) & 0xFFFF) <= 0x8000) {
        ((void (*)(Camera *, s32)) (*(s32 *)njRollCameraInterestSlot))(&camera, 0x8000);
    }
    ((void (*)(Camera *)) (*(s32 *)njSetCameraSlot))(&camera);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuScreenIconAnim;
    sprite.ang = 0;
    if (((gMenuWheel.spin == 0) && (gMenuWheel.turn == 0)) && (0.0f <= gMenuWheel.pulse)) {
        sprite.p.x = njSin(gMenuWheel.choice << 14) * 4.0f;
        sprite.p.y = (gMenuWheel.choice < 4) ? (3.0f) : (-3.0f);
        sprite.p.z = njCos(gMenuWheel.choice << 14) * 4.0f;
        ScreenUnscalePoint(0, &sprite, &pos);
        sprite.p.x = pos.x;
        sprite.p.y = pos.y;
        gMenuWheel.x = pos.x;
        gMenuWheel.y = pos.y;
        if (gMenuWheel.pulse < 0.4f) {
            sprite.sx = sprite.sy = gMenuWheel.pulse + 1.5f;
        } else {
            sprite.sx = sprite.sy = (0.8f - gMenuWheel.pulse) + 1.5f;
        }
        DrawSpriteScaled(&sprite, gMenuWheelPages[gMenuWheel.choice], -2.2f, 0x32);
    }
    sprite.sy = (sprite.sx = 0.12f);
    for (i = 0; i < 4; i++) {
        sprite.p.x = njSin(i << 14) * 4.0f;
        sprite.p.y = 3.0f;
        sprite.p.z = njCos(i << 14) * 4.0f;
        ((void (*)(NJS_SPRITE *, s32, u32)) (*(s32 *)njDrawSprite3DSlot))(&sprite, gMenuWheelPages[i], 0x12);
        if (((((gMenuWheel.choice == 0) && (i == 0)) || ((gMenuWheel.choice == 1) && (i == 1))) || ((gMenuWheel.choice == 2) && (i == 2))) || ((gMenuWheel.choice == 3) && (i == 3))) {
            ScreenUnscalePoint(0, &sprite, &pos);
            gMenuWheel.x = pos.x;
            gMenuWheel.y = pos.y;
        }
        sprite.p.y = -3.0f;
        ((void (*)(NJS_SPRITE *, s32, u32)) (*(s32 *)njDrawSprite3DSlot))(&sprite, gMenuWheelPages[i + 4], 0x12);
        if (((((gMenuWheel.choice == 4) && (i == 0)) || ((gMenuWheel.choice == 5) && (i == 1))) || ((gMenuWheel.choice == 6) && (i == 2))) || ((gMenuWheel.choice == 7) && (i == 3))) {
            ScreenUnscalePoint(0, &sprite, &pos);
            gMenuWheel.x = pos.x;
            gMenuWheel.y = pos.y;
        }
    }
    if (EvtScnrFlagGet(0x8DF)) {
        sprite.sy = sprite.sx = 1.0f;
        for (n = 0; n < 8; n++) {
            s32 angle;
            s8 kind;
            if (((gMenuTutorialArrows[n].kind == 0xFFFF) || (gMenuTutorialArrows[n].unk8 != 0)) || (gMenuTutorialArrows[n].unk7 == (-1))) {
                continue;
            }
            sprite.tanim = gMenuPointerAnim;
            sprite.tlist = &gMenuTexList;
            angle = (gMenuTutorialArrows[n].choice & 3) << 14;
            sprite.p.x = njSin(angle) * 3.5f;
            sprite.p.z = njCos(angle) * 3.5f;
            if (gMenuTutorialArrows[n].choice >= 4) {
                sprite.p.y = -9.0f;
            } else {
                sprite.p.y = 9.0f;
            }
            kind = gMenuTutorialArrows[n].bob;
            if (kind == 1) {
                sprite.p.x += __builtin_fabsf((gMenuFrame % 24) - 12) / 6.0f;
            }
            if (kind == 0) {
                sprite.p.y += __builtin_fabsf((gMenuFrame % 24) - 12) / 6.0f;
            }
            if (((u32) (((u16) gMenuWheel.base) - 0x4000)) > 0x8000) {
                sprite.ang = -0x4000;
            } else {
                sprite.ang = 0x4000;
            }
            ScreenUnscalePoint(0, &sprite, &pos);
            sprite.p.x = pos.x;
            sprite.p.y = pos.y;
            if (gMenuTutorialArrows[n].choice == gMenuWheel.choice) {
                DrawSpriteScaled(&sprite, 0, -2.2f, 0x33);
            } else {
                DrawSpriteScaled(&sprite, 0, -250.0f, 0x33);
            }
        }
    }
    njCnkSetGaMultiAmbient(0.2f, 0.2f, 0.2f);
    njCnkSetGaMultiLightNum(1);
    light.x = 0;
    light.y = -0.3f;
    light.z = 0.8f;
    ((void (*)(NJS_POINT3 *)) (*(s32 *)njUnitVectorSlot))(&light);
    ((void (*)(f32, f32, f32)) (*(s32 *)njCnkSetGaMultiLightVectorSlot))(light.x, light.y, light.z);
    njCnkSetGaMultiLightColor(1, 1.0f, 1.0f, 1.0f);
    njCnkSetGaMultiLightSpecular(1, 0);
    njCnkSetGaMultiLightSpecularIntensity(1, 1.0f);
    njCnkSetGaMultiLightAlpha(1, 1.0f);
    njCnkSetGaMultiExtraColorSwitch(0);
    func_0025E0B8(0);
    njCnkSetGaMultiLightMatrices();
    ((void (*)(void *)) (*(s32 *)njCnkGaMultiDrawObjectSlot))(gMenuPackModelChunk);
    ((void (*)(s32)) (*(s32 *)njTextureFilterModeSlot))(0);
    window.dist = gFieldDisplay.dist;
    window.w = gFieldDisplay.w;
    window.h = gFieldDisplay.h;
    window.cx = 320.0f;
    window.cy = 240.0f;
    DrawQuadTexture(&window);
    if (gMenuWheel.frames >= 8) {
        Corner corner[3];

        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        {
            Offsets offsets = gMenuTutorialPointerOffsets;

            corner[0].x = gMenuWheel.x;
            corner[0].y = gMenuWheel.y - 16.0f;
            corner[1].x = 416.0f + offsets.offset[gMenuWheelPages[gMenuWheel.choice]];
            corner[1].y = 276.0f;
            corner[2].x = corner[1].x + 120.0f - 2.0f * offsets.offset[gMenuWheelPages[gMenuWheel.choice]];
            corner[2].y = 276.0f;
            corner[0].z = corner[1].z = corner[2].z = 0.03125f;
            corner[0].color = 0xFFA0A0C0;
            corner[1].color = corner[2].color = 0xFF000070;
            ((void (*)(Corner *, s32, s32)) (*(s32 *)njDrawPolygonSlot))(corner, 3, 1);
        }
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 6);
    }
}
