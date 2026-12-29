#include "common.h"
#include "field_draw.h"
#include "field_menu.h"
#include "slots.h"

typedef struct {
    f32 unk0;
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;
} Quad;

typedef struct {
    s32 unk0;
    f32 unk4;
    f32 x1;
    f32 y1;
} Surface;

typedef struct {
    u16 id;
    u8 pad2[4];
    s8 kind;
    s8 unk7;
    s8 unk8;
    u8 pad9;
    s16 place;
    u8 padC[6];
} Marker;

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

extern Surface gFieldDisplay;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM gMenuScreenIconAnim[];
extern NJS_TEXANIM gMenuPointerAnim[];
extern Marker gMenuTutorialArrows[8];
extern Offsets gMenuTutorialPointerOffsets;
extern volatile s32 gMenuFrame;
extern void *gMenuPackModelChunk;
extern s32 EvtScnrFlagGet(s32 flag);
extern s32 DrawQuadTexture(Quad *quad);
extern void DrawSpriteScaled(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);

/* the wheel of menus: the ring of icons with the chosen one enlarged, the
 * tutorial's arrows, the pack in the middle and the pointer to the help text */
void MenuTutorialDraw(void) {
    NJS_POINT2 pos;
    Quad quad;
    Camera camera;
    NJS_SPRITE sprite;
    NJS_POINT3 light;
    Quad window;
    s32 i;
    s32 n;

    quad.unk0 = gFieldDisplay.unk4;
    quad.x1 = gFieldDisplay.x1;
    quad.y1 = gFieldDisplay.y1;
    quad.x2 = gMenuWheel.unk30;
    quad.y2 = gMenuWheel.unk34 + 64.0f;
    DrawQuadTexture(&quad);
    njInitCamera(&camera);
    njSetCameraAngle(&camera, 0x6000);
    ((void (*)(Camera *, f32, f32, f32)) (*(s32 *)njTranslateCameraPositionSlot))(&camera, 0.0f, 0.0f, 16.0f);
    ((void (*)(Camera *, s32)) (*(s32 *)njRotateCameraPositionXSlot))(&camera, (gMenuWheel.base - 0x1010) & 0xFFFF);
    ((void (*)(Camera *, s32)) (*(s32 *)njRotateCameraPositionYSlot))(&camera, gMenuWheel.unk28);
    ((void (*)(Camera *, f32, f32, f32)) (*(s32 *)njPointCameraInterestSlot))(&camera, 0.0f, 0.0f, 0.0f);
    if (((gMenuWheel.base - 0x5010) & 0xFFFF) <= 0x8000) {
        ((void (*)(Camera *, s32)) (*(s32 *)njRollCameraInterestSlot))(&camera, 0x8000);
    }
    ((void (*)(Camera *)) (*(s32 *)njSetCameraSlot))(&camera);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuScreenIconAnim;
    sprite.ang = 0;
    if (((gMenuWheel.spin == 0) && (gMenuWheel.turn == 0)) && (0.0f <= gMenuWheel.unk2C)) {
        sprite.p.x = njSin(gMenuWheel.choice << 14) * 4.0f;
        sprite.p.y = (gMenuWheel.choice < 4) ? (3.0f) : (-3.0f);
        sprite.p.z = njCos(gMenuWheel.choice << 14) * 4.0f;
        ScreenUnscalePoint(0, &sprite, &pos);
        sprite.p.x = pos.x;
        sprite.p.y = pos.y;
        gMenuWheel.x = pos.x;
        gMenuWheel.y = pos.y;
        if (gMenuWheel.unk2C < 0.4f) {
            sprite.sx = sprite.sy = gMenuWheel.unk2C + 1.5f;
        } else {
            sprite.sx = sprite.sy = (0.8f - gMenuWheel.unk2C) + 1.5f;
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
            if (((gMenuTutorialArrows[n].id == 0xFFFF) || (gMenuTutorialArrows[n].unk8 != 0)) || (gMenuTutorialArrows[n].unk7 == (-1))) {
                continue;
            }
            sprite.tanim = gMenuPointerAnim;
            sprite.tlist = &gMenuTexList;
            angle = (gMenuTutorialArrows[n].place & 3) << 14;
            sprite.p.x = njSin(angle) * 3.5f;
            sprite.p.z = njCos(angle) * 3.5f;
            if (gMenuTutorialArrows[n].place >= 4) {
                sprite.p.y = -9.0f;
            } else {
                sprite.p.y = 9.0f;
            }
            kind = gMenuTutorialArrows[n].kind;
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
            if (gMenuTutorialArrows[n].place == gMenuWheel.choice) {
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
    window.unk0 = gFieldDisplay.unk4;
    window.x1 = gFieldDisplay.x1;
    window.y1 = gFieldDisplay.y1;
    window.x2 = 320.0f;
    window.y2 = 240.0f;
    DrawQuadTexture(&window);
    if (gMenuWheel.unk4 >= 8) {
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
