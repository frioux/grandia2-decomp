#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 toX;
    f32 toY;
} Scroll1C60A0;

extern s32 D_00246C30;
extern Scroll1C60A0 gMenuScroll;
extern void func_00222518(f32 *a, f32 *b);
extern s32 AreaMapInput(void);
extern void AreaMapDraw(void);

typedef struct {
    f32 x, y, z;
    f32 u, v;
    u32 col;
} Vertex;

typedef struct {
    f32 a, r, g, b;
} Argb;

typedef struct {
    NJS_POINT2 trail[16];
    NJS_POINT2 target;
    NJS_POINT2 base;
} Cursor;

typedef f32 Spot[8][2];

typedef struct {
    NJS_TEXANIM anim[2];
} Anims;

extern Anims D_002428B0;
extern NJS_TEXLIST *gMenuTextTexList[];
extern NJS_TEXLIST *gMenuTexList[];
extern NJS_TEXANIM D_002421B8[];
extern Cursor gAreaMapCursor;
extern u8 D_00238624;
extern s32 D_00238610;
extern f32 D_00238614;
extern f32 D_00238618;
extern f32 D_0023861C;
extern f32 D_00238620;
extern Spot D_00238490[];
extern s32 D_00246C2C;
extern s32 D_00246C48;
extern s32 D_00246C24;
extern s32 *D_00246C18;
extern u16 gFieldMap;
extern s32 ScriptVarRead(s32 arg0, s32 var);
extern s32 AreaMapStepToward(f32 *pos, f32 *to, s32 step);

#define njSetConstantMaterialFn ((void (*)(Argb *))*(s32 *)njSetConstantMaterialSlot)

/* slide the view toward its target and draw it */
void AreaMapUpdate(void) {
    s32 draw = 1;
    f32 step[4];
    f32 delta[4];
    f32 pad[4];

    if (D_00246C30 != 0) {
        if (gMenuScroll.x == gMenuScroll.toX && gMenuScroll.y == gMenuScroll.toY) {
            func_00222518(&pad[0], &pad[1]);
            if (pad[1] == 0.0f) {
                draw = AreaMapInput();
            }
        } else {
            if (gMenuScroll.x < gMenuScroll.toX || gMenuScroll.toX < gMenuScroll.x) {
                delta[0] = gMenuScroll.toX - gMenuScroll.x;
                if (delta[0] > 0.0f) {
                    step[0] = -6.0f;
                    if (delta[0] < -step[0]) {
                        step[0] = -delta[0];
                    }
                } else {
                    step[0] = 6.0f;
                    if (-delta[0] < step[0]) {
                        step[0] = -delta[0];
                    }
                }
            } else {
                step[0] = 0;
            }
            if (gMenuScroll.y < gMenuScroll.toY || gMenuScroll.toY < gMenuScroll.y) {
                delta[1] = gMenuScroll.toY - gMenuScroll.y;
                if (delta[1] > 0.0f) {
                    step[1] = -6.0f;
                    if (delta[1] < -step[1]) {
                        step[1] = -delta[1];
                    }
                } else {
                    step[1] = 6.0f;
                    if (-delta[1] < step[1]) {
                        step[1] = -delta[1];
                    }
                }
            } else {
                step[1] = 0;
            }
            if (step[0] != 0.0f && step[1] != 0.0f) {
                if (__builtin_fabsf(delta[0]) > __builtin_fabsf(delta[1]) + __builtin_fabsf(delta[1])) {
                    step[1] *= 0.5f;
                } else if (__builtin_fabsf(delta[1]) > __builtin_fabsf(delta[0]) + __builtin_fabsf(delta[0])) {
                    step[0] *= 0.5f;
                }
            }
            gMenuScroll.x -= step[0];
            gMenuScroll.y -= step[1];
        }
        if (draw == 1) {
            AreaMapDraw();
        }
    }
}

/* draws the picture of places: the map, the place markers and the cursor's
 * trail */
void AreaMapDraw(void) {
    NJS_SPRITE sprite;
    Anims anims = D_002428B0;
    Vertex quad[4];
    Argb color;
    s32 *list;
    s32 i;
    f32 w;
    f32 h;

    ((void (*)(s32))*(s32 *)njTextureFilterModeSlot)(0);
    ((void (*)(s32, s32))*(s32 *)njColorBlendingModeSlot)(0, 8);
    ((void (*)(s32, s32))*(s32 *)njColorBlendingModeSlot)(1, 6);
    ((void (*)(u32))*(s32 *)njPrintColorSlot)(0xFFC0C000);
    ((void (*)(u32))*(s32 *)njPrintColorSlot)(0xFFC0C0C0);

    w = anims.anim[0].sx;
    h = anims.anim[0].sy;
    quad[0].col = quad[1].col = quad[2].col = quad[3].col = 0xFFFFFFFF;
    quad[0].x = quad[1].x = 0.0f;
    quad[2].x = quad[3].x = w;
    quad[0].y = quad[2].y = 0.0f;
    quad[1].y = quad[3].y = h;
    quad[0].z = quad[1].z = quad[2].z = quad[3].z = 0.03125f;
    quad[0].u = quad[1].u = 0.0f;
    quad[2].u = quad[3].u = 1.0f;
    quad[0].v = quad[2].v = 0.0f;
    quad[1].v = quad[3].v = 1.0f;
    ((void (*)(Vertex *, s32, u32, s32))*(s32 *)njDrawTextureSlot)(quad, 4, gFieldMap | 0x40000, 0);

    list = D_00246C18;
    if (AreaMapStepToward((f32 *)&gAreaMapCursor.trail[0], (f32 *)&gAreaMapCursor.target, 0x10) == 1) {
        if (D_00238624 == 0) {
            D_00238624 = 1;
            gAreaMapCursor.base.x = gAreaMapCursor.trail[0].x;
            gAreaMapCursor.base.y = gAreaMapCursor.trail[0].y;
        }
        gAreaMapCursor.target.x = ((f32 (*)(f32))*(s32 *)njRoundOffSlot)(gAreaMapCursor.base.x + ((f32 (*)(f32))*(s32 *)sinfSlot)((f32)(D_00238610 * 3.141592 / 180.0 * 4.0)) * 6.0f);
        gAreaMapCursor.target.y = ((f32 (*)(f32))*(s32 *)njRoundOffSlot)(gAreaMapCursor.base.y + 2.0f * ((f32 (*)(f32))*(s32 *)sinfSlot)((f32)(D_00238610 * 3.141592 / 180.0 * 8.0)));
        D_00238610++;
    }

    sprite.tlist = (NJS_TEXLIST *)gMenuTextTexList;
    sprite.tanim = anims.anim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    for (i = 0; i < D_00246C24; i++, list++) {
        if (D_00246C2C == *list) {
            anims.anim[1].texid = i + 8;
        } else {
            anims.anim[1].texid = i;
        }
        sprite.p.x = D_00238490[ScriptVarRead(1, 0x102) & 0xF][*list][0] - gMenuScroll.x;
        sprite.p.y = D_00238490[ScriptVarRead(1, 0x102) & 0xF][*list][1] - gMenuScroll.y;
        ((void (*)(NJS_SPRITE *, s32, f32, u32))*(s32 *)njDrawSprite2DSlot)(&sprite, 1, -16.0f, 0x20);
    }

    ((void (*)(s32))*(s32 *)njControl3DSlot)(4);
    ((void (*)(u32, s32))*(s32 *)njSetConstantAttrSlot)(0xFFFFFFFF, 0x100000);
    if (D_00246C48 == 1) {
        D_00238618 = 1.0f;
        D_00238614 -= 0.06f;
        D_0023861C = 1.0f;
        D_00238620 = 1.0f;
    }
    color.a = D_00238614;
    color.r = D_00238618;
    color.g = D_0023861C;
    color.b = D_00238620;
    njSetConstantMaterialFn(&color);
    sprite.tlist = (NJS_TEXLIST *)gMenuTexList;
    sprite.tanim = D_002421B8;
    sprite.p.x = gAreaMapCursor.trail[0].x;
    sprite.p.y = gAreaMapCursor.trail[0].y;
    if (D_00246C48 == 1) {
        ((void (*)(NJS_SPRITE *, s32, f32, u32))*(s32 *)njDrawSprite2DSlot)(&sprite, 7, -15.0f, 0x22);
        ((void (*)(s32))*(s32 *)njControl3DSlot)(0);
        return;
    }
    ((void (*)(NJS_SPRITE *, s32, f32, u32))*(s32 *)njDrawSprite2DSlot)(&sprite, 7, -15.0f, 0x20);
    for (i = 1; i < 16; i++) {
        gAreaMapCursor.trail[16 - i].x = gAreaMapCursor.trail[15 - i].x;
        gAreaMapCursor.trail[16 - i].y = gAreaMapCursor.trail[15 - i].y;
        switch (i) {
        case 2:
        case 4:
        case 6:
            color.a -= 0.15f;
            sprite.p.x = gAreaMapCursor.trail[i].x;
            sprite.p.y = gAreaMapCursor.trail[i].y;
            ((void (*)(NJS_SPRITE *, s32, f32, u32))*(s32 *)njDrawSprite2DSlot)(&sprite, 7, -15.0f - i * 0.1f, 0x22);
            break;
        }
    }
    ((void (*)(s32))*(s32 *)njControl3DSlot)(0);
}
