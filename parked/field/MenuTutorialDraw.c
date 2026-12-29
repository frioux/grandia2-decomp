/* Score 1802: draws the wheel of places: the ring of markers, the party's
 * figures on it and the pointer to the chosen one. Data and control flow are
 * worked out; the order of a few loads and of the pointer's stores differ. */
#include "common.h"
#include "field_draw.h"

typedef struct {
    f32 unk0;
    s32 unk4;
    s32 unk8;
    s32 chosen;
    NJS_POINT2 at;
    s32 unk18;
    s32 unk1C;
    s32 turn;
    s32 unk24;
    s32 spin;
    f32 pulse;
    f32 width;
    f32 height;
} Wheel;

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
} Matrix;

extern Wheel gMenuWheel;
extern Surface gFieldDisplay;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM gMenuScreenIconAnim[];
extern NJS_TEXANIM gMenuPointerAnim[];
extern Marker gMenuTutorialArrows[8];
extern s8 gMenuWheelPages[];
extern Offsets D_002425D0;
extern s32 gMenuFrame;
extern void *gMenuPackModelChunk;
extern s32 EvtScnrFlagGet(s32 flag);
extern s32 DrawQuadTexture(Quad *quad);
extern void DrawSpriteScaled(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);

void MenuTutorialDraw(void) {
    NJS_POINT2 pos;
    Quad quad;
    Matrix matrix;
    NJS_SPRITE sprite;
    NJS_POINT3 light;
    Quad window;
    s32 i;
    s32 n;
    do {
    }
    while (0);
    quad.unk0 = gFieldDisplay.unk4;
    quad.x1 = gFieldDisplay.x1;
    quad.y1 = gFieldDisplay.y1;
    quad.x2 = gMenuWheel.width;
    quad.y2 = gMenuWheel.height + 64.0f;
    DrawQuadTexture(&quad);
    ((void (*)(Matrix *)) (*((s32 *) 0x10070C)))(&matrix);
    ((void (*)(Matrix *, s32)) (*((s32 *) 0x100960)))(&matrix, 0x6000);
    ((void (*)(Matrix *, f32, f32, f32)) (*((s32 *) 0x100A78)))(&matrix, 0.0f, 0.0f, 16.0f);
    ((void (*)(Matrix *, s32)) (*((s32 *) 0x1008F8)))(&matrix, (gMenuWheel.turn - 0x1010) & 0xFFFF);
    ((void (*)(Matrix *, s32)) (*((s32 *) 0x100900)))(&matrix, gMenuWheel.spin);
    ((void (*)(Matrix *, f32, f32, f32)) (*((s32 *) 0x1007FC)))(&matrix, 0.0f, 0.0f, 0.0f);
    if (((gMenuWheel.turn - 0x5010) & 0xFFFF) <= 0x8000) {
        ((void (*)(Matrix *, s32)) (*((s32 *) 0x1008F0)))(&matrix, 0x8000);
    }
    ((void (*)(Matrix *)) (*((s32 *) 0x10095C)))(&matrix);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuScreenIconAnim;
    sprite.ang = 0;
    if (((gMenuWheel.unk1C == 0) && (gMenuWheel.unk24 == 0)) && (0.0f <= gMenuWheel.pulse)) {
        f32 size;
        sprite.p.x = ((f32 (*)(s32)) (*((s32 *) 0x100A44)))(gMenuWheel.chosen << 14) * 4.0f;
        sprite.p.y = (gMenuWheel.chosen < 4) ? (3.0f) : (-3.0f);
        sprite.p.z = ((f32 (*)(s32)) (*((s32 *) 0x100598)))(gMenuWheel.chosen << 14) * 4.0f;
        ScreenUnscalePoint(0, &sprite, &pos);
        gMenuWheel.at.x = pos.x;
        gMenuWheel.at.y = pos.y;
        sprite.p.x = pos.x;
        sprite.p.y = pos.y;
        if (gMenuWheel.pulse < 0.4f) {
            size = gMenuWheel.pulse + 1.5f;
        } else {
            size = (0.8f - gMenuWheel.pulse) + 1.5f;
        }
        sprite.sx = size;
        do {
        }
        while (0);
        sprite.sy = size;
        DrawSpriteScaled(&sprite, gMenuWheelPages[gMenuWheel.chosen], -2.2f, 0x32);
    }
    sprite.sy = (sprite.sx = 0.12f);
    for (i = 0; i < 4; i++) {
        sprite.p.x = ((f32 (*)(s32)) (*((s32 *) 0x100A44)))(i << 14) * 4.0f;
        sprite.p.y = 3.0f;
        sprite.p.z = ((f32 (*)(s32)) (*((s32 *) 0x100598)))(i << 14) * 4.0f;
        ((void (*)(NJS_SPRITE *, s32, u32)) (*((s32 *) 0x100618)))(&sprite, gMenuWheelPages[i], 0x12);
        if (((((gMenuWheel.chosen == 0) && (i == 0)) || ((gMenuWheel.chosen == 1) && (i == 1))) || ((gMenuWheel.chosen == 2) && (i == 2))) || ((gMenuWheel.chosen == 3) && (i == 3))) {
            ScreenUnscalePoint(0, &sprite, &pos);
            gMenuWheel.at.x = pos.x;
            gMenuWheel.at.y = pos.y;
        }
        sprite.p.y = -3.0f;
        ((void (*)(NJS_SPRITE *, s32, u32)) (*((s32 *) 0x100618)))(&sprite, gMenuWheelPages[i + 4], 0x12);
        if (((((gMenuWheel.chosen == 4) && (i == 0)) || ((gMenuWheel.chosen == 5) && (i == 1))) || ((gMenuWheel.chosen == 6) && (i == 2))) || ((gMenuWheel.chosen == 7) && (i == 3))) {
            ScreenUnscalePoint(0, &sprite, &pos);
            gMenuWheel.at.x = pos.x;
            gMenuWheel.at.y = pos.y;
        }
    }
    if (EvtScnrFlagGet(0x8DF)) {
        sprite.sx = (sprite.sy = 1.0f);
        for (n = 0; n < 8; n++) {
            s32 angle;
            s8 kind;
            if (((gMenuTutorialArrows[n].id == 0xFFFF) || (gMenuTutorialArrows[n].unk8 != 0)) || (gMenuTutorialArrows[n].unk7 == (-1))) {
                continue;
            }
            sprite.tanim = gMenuPointerAnim;
            sprite.tlist = &gMenuTexList;
            angle = (gMenuTutorialArrows[n].place & 3) << 14;
            sprite.p.x = ((f32 (*)(s32)) (*((s32 *) 0x100A44)))(angle) * 3.5f;
            sprite.p.z = ((f32 (*)(s32)) (*((s32 *) 0x100598)))(angle) * 3.5f;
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
            if (((u32) (((u16) gMenuWheel.turn) - 0x4000)) > 0x8000) {
                sprite.ang = -0x4000;
            } else {
                sprite.ang = 0x4000;
            }
            ScreenUnscalePoint(0, &sprite, &pos);
            sprite.p.x = pos.x;
            sprite.p.y = pos.y;
            if (gMenuTutorialArrows[n].place == gMenuWheel.chosen) {
                DrawSpriteScaled(&sprite, 0, -2.2f, 0x33);
            } else {
                DrawSpriteScaled(&sprite, 0, -250.0f, 0x33);
            }
        }
    }
    ((void (*)(f32, f32, f32)) (*((s32 *) 0x10334C)))(0.2f, 0.2f, 0.2f);
    ((void (*)(s32)) (*((s32 *) 0x103364)))(1);
    light.x = 0;
    light.y = -0.3f;
    light.z = 0.8f;
    ((void (*)(NJS_POINT3 *)) (*((s32 *) 0x100AA4)))(&light);
    ((void (*)(f32, f32, f32)) (*((s32 *) 0x103390)))(light.x, light.y, light.z);
    ((void (*)(s32, f32, f32, f32)) (*((s32 *) 0x10336C)))(1, 1.0f, 1.0f, 1.0f);
    ((void (*)(s32, s32)) (*((s32 *) 0x10337C)))(1, 0);
    ((void (*)(s32, f32)) (*((s32 *) 0x103380)))(1, 1.0f);
    ((void (*)(s32, f32)) (*((s32 *) 0x103368)))(1, 1.0f);
    ((void (*)(s32)) (*((s32 *) 0x103350)))(0);
    ((void (*)(s32)) (*((s32 *) 0x103394)))(0);
    ((void (*)(void)) (*((s32 *) 0x103370)))();
    ((void (*)(void *)) (*((s32 *) 0x103304)))(gMenuPackModelChunk);
    ((void (*)(s32)) (*((s32 *) 0x100A68)))(0);
    window.unk0 = gFieldDisplay.unk4;
    window.x1 = gFieldDisplay.x1;
    window.y1 = gFieldDisplay.y1;
    window.x2 = 320.0f;
    window.y2 = 240.0f;
    DrawQuadTexture(&window);
    if (gMenuWheel.unk4 >= 8) {
        Corner corner[3];
        Offsets offsets;
        s32 n;
        ((void (*)(s32, s32)) (*((s32 *) 0x100588)))(0, 8);
        ((void (*)(s32, s32)) (*((s32 *) 0x100588)))(1, 10);
        do {
        }
        while (0);
        corner[0].x = gMenuWheel.at.x;
        corner[0].y = gMenuWheel.at.y - 16.0f;
        offsets = D_002425D0;
        n = gMenuWheelPages[gMenuWheel.chosen];
        do {
        }
        while (0);
        corner[1].x = offsets.offset[n] + 416.0f;
        corner[0].color = 0xFFA0A0C0;
        corner[1].y = 276.0f;
        do {
            corner[1].color = 0xFF000070;
        }
        while (0);
        corner[2].y = 276.0f;
        corner[2].color = 0xFF000070;
        corner[2].x = (corner[1].x + 120.0f) - (2.0f * offsets.offset[n]);
        corner[0].z = (corner[1].z = (corner[2].z = 0.03125f));
        ((void (*)(Corner *, s32, s32)) (*((s32 *) 0x1005E4)))(corner, 3, 1);
        ((void (*)(s32, s32)) (*((s32 *) 0x100588)))(0, 8);
        ((void (*)(s32, s32)) (*((s32 *) 0x100588)))(1, 6);
    }
}
