/* Parked: score 485. Draws the command wheel: the shapes on the ground, the eight icons, the label's triangle; only the schedule of the triangle's last stores differs (the glyph's width is loaded, and the third colour stored, a little earlier). */
#include "common.h"
#include "ninja.h"
#include "slots.h"
#undef func_0025E0B8
#define func_0025E0B8 ((void (*)(s32)) * (s32 *)func_0025E0B8Slot)
#undef njCnkSetEasyLight
#define njCnkSetEasyLight ((void (*)(f32, f32, f32)) * (s32 *)njCnkSetEasyLightSlot)
#undef njCnkSetEasyLightColor
#define njCnkSetEasyLightColor ((void (*)(f32, f32, f32)) * (s32 *)njCnkSetEasyLightColorSlot)
#undef njCnkSetEasyLightIntensity
#define njCnkSetEasyLightIntensity ((void (*)(f32, f32)) * (s32 *)njCnkSetEasyLightIntensitySlot)
#undef njCnkSetGaMultiAmbient
#define njCnkSetGaMultiAmbient ((void (*)(f32, f32, f32)) * (s32 *)njCnkSetGaMultiAmbientSlot)
#undef njCnkSetGaMultiExtraColorSwitch
#define njCnkSetGaMultiExtraColorSwitch ((void (*)(s32)) * (s32 *)njCnkSetGaMultiExtraColorSwitchSlot)
#undef njCnkSetGaMultiLightAlpha
#define njCnkSetGaMultiLightAlpha ((void (*)(s32, f32)) * (s32 *)njCnkSetGaMultiLightAlphaSlot)
#undef njCnkSetGaMultiLightColor
#define njCnkSetGaMultiLightColor ((void (*)(s32, f32, f32, f32)) * (s32 *)njCnkSetGaMultiLightColorSlot)
#undef njCnkSetGaMultiLightMatrices
#define njCnkSetGaMultiLightMatrices ((void (*)(void)) * (s32 *)njCnkSetGaMultiLightMatricesSlot)
#undef njCnkSetGaMultiLightNum
#define njCnkSetGaMultiLightNum ((void (*)(s32)) * (s32 *)njCnkSetGaMultiLightNumSlot)
#undef njCnkSetGaMultiLightSpecular
#define njCnkSetGaMultiLightSpecular ((void (*)(s32, s32)) * (s32 *)njCnkSetGaMultiLightSpecularSlot)
#undef njCnkSetGaMultiLightSpecularIntensity
#define njCnkSetGaMultiLightSpecularIntensity ((void (*)(s32, f32)) * (s32 *)njCnkSetGaMultiLightSpecularIntensitySlot)
#undef njColorBlendingMode
#define njColorBlendingMode ((void (*)(s32, s32)) * (s32 *)njColorBlendingModeSlot)
#undef njPopMatrixEx
#define njPopMatrixEx ((void (*)(void)) * (s32 *)njPopMatrixExSlot)
#undef njQuadTextureEnd
#define njQuadTextureEnd ((void (*)(void)) * (s32 *)njQuadTextureEndSlot)
#undef njQuadTextureStart
#define njQuadTextureStart ((void (*)(s32)) * (s32 *)njQuadTextureStartSlot)
#undef njSetQuadTexture
#define njSetQuadTexture ((void (*)(s32, u32)) * (s32 *)njSetQuadTextureSlot)
#undef njSetTexture
#define njSetTexture ((s32 (*)(void *)) * (s32 *)njSetTextureSlot)
#undef njSin
#define njSin ((f32 (*)(s32)) * (s32 *)njSinSlot)

typedef struct {
    f32 x;
    f32 y;
} Point;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    f32 x;
    f32 z;
} Ground;

typedef struct {
    u8 unk0[0x58];
    s32 target;
} Command;

typedef struct {
    s32 kind;
    s32 timer;
    s32 unk8;
    s32 selected;
    Point cursor;
    Command *command;
    s32 busy;
    s32 angle;
    s32 unk24;
    s32 tilt;
    f32 pulse;
    Point window;
    s32 noEscape;
    u8 unk3C[0x38];
    s32 closing;
    s32 ring;
    u8 unk7C[0x10];
    s32 ringKind;
    Ground spots[5];
    s32 spot;
    s32 marked;
    Point mark;
} Gate;

typedef struct {
    u8 unk0[8];
    f32 x;
    f32 y;
    f32 z;
    u8 unk14[4];
    s32 angle;
    u8 unk1C[4];
    f32 sx;
    f32 sy;
    f32 sz;
} Model;

typedef struct {
    s32 id;
    u8 unk4[0x7C];
    Vec position;
    u8 unk8C[0xC];
    Vec offset;
    u8 unkA4[0x1B0];
} Unit;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 sy;
    f32 sx;
    s32 unk14;
    void *texture;
    void *frames;
} Sprite;

typedef struct {
    f32 distance;
    f32 width;
    f32 height;
    f32 x;
    f32 y;
} View;

typedef struct {
    f32 sx;
    f32 sy;
    s32 unk8;
    s32 unkC;
    u8 pad[0x10];
} Scale;

typedef struct {
    f32 width;
    f32 height;
    u8 unk8[0x18];
} Glyph;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} Vertex;

typedef struct {
    u8 unk0[0x40];
} Object;

extern Gate *btlTargetMenu;
extern void *D_001703A4;
extern Model *D_001703A8;
extern void *D_001703AC;
extern Model *D_001703B0;
extern void *D_001703B4;
extern Model *D_001703B8;
extern Unit btlUnits[];
extern u8 D_00161AC0[];
extern void *D_00161AD4;
extern u8 D_001689A0[];
extern Glyph D_00168A58[];
extern u8 D_00165738[];
extern f32 func_00118688(s32);
extern void DrawViewSet(s32);
extern void func_0013C110(void);
extern void func_0013CB10(void);
extern void func_0010E170(View *);
extern void func_0010DFD8(Sprite *, s32, s32, f32);
extern void func_00118B08(Scale *, Glyph *, f32, f32, f32);

#define DrawModel ((void (*)(Model *)) * (s32 *)njCnkEasyDrawObjectSlot)
#define SetBank ((void (*)(s32)) * (s32 *)njTextureFilterModeSlot)

void func_0013B598(void) {
    View view;
    Object object;
    Sprite sprite;
    Vec vector;
    Point second;
    Point third;
    View full;
    Scale scale;
    Vertex quad[3];
    Model *model;
    Unit *unit;
    s32 i;
    s32 n;
    f32 t;
    f32 wave;

    if (btlTargetMenu == 0) {
        return;
    }
    if (btlTargetMenu->kind == 0x45) {
        njSetTexture(D_001703AC);
        njCnkSetEasyLightColor(1.0f, 1.0f, 1.0f);
        njCnkSetEasyLightIntensity(0.0f, 1.0f);
        njCnkSetEasyLight(1.0f, 0.0f, 0.0f);
        D_001703B8->y = 0.0f;
        D_001703B8->x = btlTargetMenu->spots[btlTargetMenu->spot].x;
        D_001703B8->z = btlTargetMenu->spots[btlTargetMenu->spot].z;
        D_001703B8->angle = btlTargetMenu->timer * 0x555;
        D_001703B8->sy = njSin(D_001703B8->angle) * 0.1f + 1.0f;
        D_001703B8->sx = D_001703B8->sz = -njSin(D_001703B8->angle) * 0.05f + 1.0f;
        DrawModel(D_001703B8);
        D_001703B8->angle = 0;
        D_001703B8->sx = D_001703B8->sy = D_001703B8->sz = 1.0f;
        njCnkSetEasyLightIntensity(0.0f, 0.0f);
        for (i = 0; i < 5; i++) {
            if (i != btlTargetMenu->spot) {
                D_001703B8->x = btlTargetMenu->spots[i].x;
                D_001703B8->z = btlTargetMenu->spots[i].z;
                DrawModel(D_001703B8);
            }
        }
        DrawViewSet(0);
    } else if ((btlTargetMenu->kind & 0x40) && btlTargetMenu->closing < 13) {
        unit = &btlUnits[btlTargetMenu->command->target];
        if (unit->id < 4) {
            njSetTexture(D_001703AC);
            model = D_001703A8;
        } else {
            njSetTexture(D_001703B4);
            model = D_001703B0;
        }
        njCnkSetEasyLightColor(1.0f, 1.0f, 1.0f);
        njCnkSetEasyLightIntensity(0.0f, 1.0f);
        njCnkSetEasyLight(1.0f, 0.0f, 0.0f);
        model->x = unit->position.x + unit->offset.x;
        model->y = func_00118688(unit->id);
        model->z = unit->position.z + unit->offset.z;
        t = btlTargetMenu->timer & 0x1F;
        if (t < 8.0f) {
            f32 v = (8.0f - t) * 0.125f;

            wave = v * v * 0.25f - 0.25f;
        } else if (t < 16.0f) {
            f32 v = (t - 8.0f) * 0.125f;

            wave = v * v * 0.25f - 0.25f;
        } else if (t < 24.0f) {
            f32 v = (24.0f - t) * 0.125f;

            wave = v * v * -0.25f + 0.25f;
        } else {
            f32 v = (t - 24.0f) * 0.125f;

            wave = v * v * -0.25f + 0.25f;
        }
        model->sx = model->sz = wave + 1.0f;
        model->sy = 1.0f - wave;
        DrawModel(model);
        DrawViewSet(0);
    }
    SetBank(0);
    if (btlTargetMenu->ring != 0) {
        if (btlTargetMenu->ringKind == 0) {
            func_0013C110();
        } else {
            func_0013CB10();
        }
    }
    if (btlTargetMenu->kind != 0x10) {
        return;
    }
    ((void (*)(void)) * (s32 *)njPushMatrixExSlot)();
    view.distance = 200.0f;
    view.width = 640.0f;
    view.height = 480.0f;
    view.x = btlTargetMenu->window.x;
    view.y = btlTargetMenu->window.y;
    func_0010E170(&view);
    ((void (*)(Object *)) * (s32 *)njInitCameraSlot)(&object);
    ((void (*)(Object *, s32)) * (s32 *)njSetCameraAngleSlot)(&object, 0x6000);
    ((void (*)(Object *, f32, f32, f32)) * (s32 *)njTranslateCameraPositionSlot)(&object, 0.0f, 0.0f, 16.0f);
    ((void (*)(Object *, s32)) * (s32 *)njRotateCameraPositionXSlot)(&object, (btlTargetMenu->angle - 0x1010) & 0xFFFF);
    ((void (*)(Object *, s32)) * (s32 *)njRotateCameraPositionYSlot)(&object, btlTargetMenu->tilt);
    ((void (*)(Object *, f32, f32, f32)) * (s32 *)njPointCameraInterestSlot)(&object, 0.0f, 0.0f, 0.0f);
    if (((btlTargetMenu->angle - 0x5010) & 0xFFFF) <= 0x8000) {
        ((void (*)(Object *, s32)) * (s32 *)njRollCameraInterestSlot)(&object, 0x8000);
    }
    ((void (*)(Object *)) * (s32 *)njSetCameraSlot)(&object);
    sprite.texture = D_00161AD4;
    sprite.frames = D_001689A0;
    sprite.unk14 = 0;
    sprite.sy = sprite.sx = 1.0f;
    sprite.y = 3.0f;
    for (n = 0; n < 8; n++) {
        if (n & 1) {
            if (n & 2) {
                sprite.x = -4.0f;
            } else {
                sprite.x = 4.0f;
            }
            sprite.z = 0.0f;
        } else {
            sprite.x = 0.0f;
            if (n & 2) {
                sprite.z = -4.0f;
            } else {
                sprite.z = 4.0f;
            }
        }
        if (n == 4) {
            sprite.y = -3.0f;
        }
        if (n == btlTargetMenu->selected && btlTargetMenu->busy == 0 && btlTargetMenu->unk24 == 0 &&
            btlTargetMenu->pulse >= 0.0f) {
            ((void (*)(s32, Sprite *, Vec *)) * (s32 *)njProjectScreenSlot)(0, &sprite, &vector);
            if (btlTargetMenu->marked == n) {
                btlTargetMenu->mark.x = vector.x;
                btlTargetMenu->mark.y = vector.y;
            }
            btlTargetMenu->cursor.x = sprite.x = vector.x;
            btlTargetMenu->cursor.y = sprite.y = vector.y;
            sprite.sy = sprite.sx =
                (btlTargetMenu->pulse < 8.0f ? btlTargetMenu->pulse : 16.0f - btlTargetMenu->pulse) + 16.0f;
            if (n == 7 && btlTargetMenu->noEscape != 0) {
                func_0010DFD8(&sprite, 8, 0x32, -1.6f);
            } else {
                func_0010DFD8(&sprite, n, 0x32, -1.6f);
                if (n < 4) {
                    sprite.y = 3.0f;
                } else {
                    sprite.y = -3.0f;
                }
                sprite.sx = 1.0f;
                sprite.sy = 1.0f;
            }
        } else {
            if (n == 7 && btlTargetMenu->noEscape != 0) {
                ((void (*)(Sprite *, s32, s32)) * (s32 *)njDrawSprite3DSlot)(&sprite, 8, 0x12);
            } else {
                ((void (*)(Sprite *, s32, s32)) * (s32 *)njDrawSprite3DSlot)(&sprite, n, 0x12);
            }
            if (btlTargetMenu->marked == n) {
                ((void (*)(s32, Sprite *, Point *)) * (s32 *)njProjectScreenSlot)(0, &sprite, &second);
                btlTargetMenu->mark.x = second.x;
                btlTargetMenu->mark.y = second.y;
            }
            if (n == btlTargetMenu->selected) {
                ((void (*)(s32, Sprite *, Point *)) * (s32 *)njProjectScreenSlot)(0, &sprite, &third);
                btlTargetMenu->cursor.x = third.x;
                btlTargetMenu->cursor.y = third.y;
            }
        }
    }
    njCnkSetGaMultiAmbient(0.2f, 0.2f, 0.2f);
    njCnkSetGaMultiLightNum(1);
    vector.x = 0.0f;
    vector.y = -0.3f;
    vector.z = 0.8f;
    ((void (*)(Vec *)) * (s32 *)njUnitVectorSlot)(&vector);
    ((void (*)(f32, f32, f32)) * (s32 *)njCnkSetGaMultiLightVectorSlot)(vector.x, vector.y, vector.z);
    njCnkSetGaMultiLightColor(1, 1.0f, 1.0f, 1.0f);
    njCnkSetGaMultiLightSpecular(1, 0);
    njCnkSetGaMultiLightSpecularIntensity(1, 1.0f);
    njCnkSetGaMultiLightAlpha(1, 1.0f);
    njCnkSetGaMultiExtraColorSwitch(0);
    func_0025E0B8(0);
    njCnkSetGaMultiLightMatrices();
    ((void (*)(void *)) * (s32 *)njCnkGaMultiDrawObjectSlot)(D_001703A4);
    SetBank(0);
    full.distance = 500.0f;
    full.width = 640.0f;
    full.height = 480.0f;
    full.x = 320.0f;
    full.y = 240.0f;
    func_0010E170(&full);
    njPopMatrixEx();
    ((void (*)(u8 *)) * (s32 *)njSetCameraSlot)(D_00165738);
    if (btlTargetMenu->timer >= 16) {
        f32 x;
        f32 y;

        njQuadTextureStart(1);
        njSetTexture(D_00161AC0);
        njSetQuadTexture(3, 0xFFFFFFFF);
        scale.sy = 1.0f;
        scale.sx = 1.0f;
        scale.unk8 = 0;
        scale.unkC = 0;
        func_00118B08(&scale, &D_00168A58[btlTargetMenu->selected], btlTargetMenu->window.x + 64.0f,
            btlTargetMenu->window.y + 56.0f, 0.625f);
        njQuadTextureEnd();
        njColorBlendingMode(0, 8);
        njColorBlendingMode(1, 10);
        quad[0].x = btlTargetMenu->cursor.x + 20.0f;
        quad[0].y = btlTargetMenu->cursor.y + 20.0f;
        x = btlTargetMenu->window.x + 64.0f;
        quad[1].x = x;
        y = btlTargetMenu->window.y + 56.0f;
        quad[0].z = quad[1].z = quad[2].z = 1.0f / 1.62f;
        y += D_00168A58[btlTargetMenu->selected].height;
        x += D_00168A58[btlTargetMenu->selected].width;
        quad[2].x = x;
        quad[2].y = quad[1].y = y;
        quad[0].color = 0xFFA0A0C0;
        quad[1].color = quad[2].color = 0xFF000070;
        ((s32 (*)(Vertex *, s32, s32)) * (s32 *)njDrawPolygonSlot)(quad, 3, 1);
        ((s32 (*)(s32, s32)) * (s32 *)njColorBlendingModeSlot)(0, 8);
        njColorBlendingMode(1, 6);
    }
}
