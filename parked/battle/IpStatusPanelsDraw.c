#include "common.h"
#include "slots.h"
/* Parked: score 2962. The four unit panels as real C; float loads and stores are ordered differently. */
#pragma oldas

typedef struct {
    s32 state;
    f32 level;
    f32 value;
    f32 scale;
} Fade00134C80;

typedef struct {
    s32 state;                  /* +0x0 */
    s32 value;
    s32 count;
    f32 shown;
    f32 x, y;                   /* +0x10 */
    f32 from_x, from_y;
    f32 jitter_x, jitter_y;     /* +0x20 */
    f32 hp, mp, sp;             /* +0x28 */
    Fade00134C80 icons[8];      /* +0x34 */
} Panel00134C80;

typedef struct {
    s32 id;
} Kind00134C80;

typedef struct {
    u8 pad0[0x48];
    s32 state;                  /* +0x48 */
    u8 pad4C[0xD4];
    Kind00134C80 *models;       /* +0x120 */
    u8 pad124[0xC];
    s32 hp_max;                 /* +0x130 */
    s32 hp;                     /* +0x134 */
    u8 pad138[0xB0];
    s32 mark;                   /* +0x1E8 */
    u8 pad1EC[0x68];
} Unit00134C80;

typedef struct {
    s32 state;
    f32 scroll;
    f32 level;
} Shared00134C80;

typedef struct {
    f32 x0, y0, x1, y1;
    f32 u0, v0, u1, v1;
} Quad00134C80;

typedef struct {
    f32 scaleX, scaleY;
    s32 angle;
    u32 flags;
    u32 colour;
    u32 specular;
} Style00134C80;

typedef struct {
    f32 x, y, z;
    u32 colour;
} Vertex00134C80;

typedef struct {
    f32 f[8];
} Frame00134C80;

extern Panel00134C80 btlIpPanels[];
extern Unit00134C80 D_00161B18_[] asm("btlUnits");
extern Shared00134C80 btlRageGaugeView;
extern s32 btlFrameCount;
extern u8 btlFxTexList;
extern void *btlMenuTexList;
extern void *btlMenuTextures;
extern s32 D_00164F70;
extern s32 btlRageDisabled;
extern Frame00134C80 btlCaptionGaugeLabels;
extern Frame00134C80 D_001680F0;
extern Frame00134C80 btlStatusIconSprites[];
extern Frame00134C80 menuTacticsSprites[];
extern u8 D_0016A2D8;
extern u32 UtilHsvToRgb(s32, f32, f32);
extern void BtlDrawNumber(s32, s32, f32 *, void *, f32);
extern void BtlSpriteDraw(Style00134C80 *, Frame00134C80 *, f32, f32, f32);
extern void func_00135F80(Vertex00134C80 *, Panel00134C80 *, f32, f32);

#define SetTexture  (*(void (**)(void *))njSetTextureSlot)
#define DrawQuad    (*(void (**)(Quad00134C80 *, f32))njDrawQuadTextureSlot)
#define DrawStrip   (*(void (**)(Vertex00134C80 *, s32, s32))njDrawPolygonSlot)

/* Draws the four unit panels and their gauges. */
void IpStatusPanelsDraw(void) {
    Quad00134C80 quad;
    Style00134C80 style;
    Vertex00134C80 v[4];
    Panel00134C80 *panel;
    Unit00134C80 *unit;
    u32 colour;
    f32 u;
    f32 at;
    f32 left;
    f32 step;
    f32 alpha;
    f32 stretch;
    s32 i;
    s32 j;
    s32 j_b;

    njQuadTextureStart(1);
    for (panel = btlIpPanels, unit = D_00161B18_, i = 0; i < 4; i++, panel++, unit++) {
        if (unit->state >= 2 && panel->state >= 0x10 && panel->value == 1) {
            SetTexture(&btlFxTexList);
            if (unit->hp >= unit->hp_max) {
                if (!(btlFrameCount & 4)) {
                    njSetQuadTexture(4, 0xFF80FFB0);
                } else {
                    njSetQuadTexture(4, 0xFFA0F0E7);
                }
            } else if (unit->hp <= 0) {
                njSetQuadTexture(4, 0xFFA00000);
            } else if ((f32) unit->hp < (f32) unit->hp_max * 0.1f) {
                if (!(btlFrameCount & 0x10)) {
                    njSetQuadTexture(4, 0xFFF02000);
                } else {
                    njSetQuadTexture(4, 0xFFA00000);
                }
            } else if ((f32) unit->hp < (f32) unit->hp_max * 0.25f) {
                njSetQuadTexture(4, 0xFFF07008);
            } else if ((f32) unit->hp < (f32) unit->hp_max * 0.5f) {
                njSetQuadTexture(4, 0xFFFFE830);
            } else {
                njSetQuadTexture(4, 0xFFFFFFFF);
            }
            quad.x0 = panel->x + panel->jitter_x + 140.0f;
            quad.y0 = (f32) (panel->y + panel->jitter_y) + 0.0;
            BtlDrawNumber(unit->hp, -4, &quad.x0, &D_0016A2D8, 0.4f);
            njSetQuadTexture(6, 0xC0FFFFFF);
            u = (f32) ((btlFrameCount << 2) & 0x1FF) * 0.00390625f;

            quad.u0 = u;
            quad.v0 = 0.1171875f;
            quad.u1 = u - panel->hp;
            quad.v1 = 0.03515625f;
            quad.x0 = panel->x + panel->jitter_x + 52.0f + 88.0f;
            quad.x1 = quad.x0 - panel->hp * 88.0f;
            quad.y0 = panel->y + panel->jitter_y + 27.5f;
            quad.y1 = quad.y0 - 4.0f;
            DrawQuad(&quad, 0.390625f);
            quad.u0 = u - 1.0f;
            quad.v0 = 0.4921875f;
            quad.v1 = 0.41015625f;
            quad.x0 = panel->x + panel->jitter_x + 52.0f;
            DrawQuad(&quad, 0.390625f);

            quad.u0 = u;
            quad.v0 = 0.2421875f;
            quad.u1 = u - panel->mp;
            quad.v1 = 0.16015625f;
            quad.x0 = panel->x + panel->jitter_x + 52.0f + 88.0f;
            quad.x1 = quad.x0 - panel->mp * 88.0f;
            quad.y0 = panel->y + panel->jitter_y + 39.5f;
            quad.y1 = quad.y0 - 4.0f;
            DrawQuad(&quad, 0.390625f);
            quad.u0 = u - 1.0f;
            quad.v0 = 0.4921875f;
            quad.v1 = 0.41015625f;
            quad.x0 = panel->x + panel->jitter_x + 52.0f;
            DrawQuad(&quad, 0.390625f);

            quad.u0 = u;
            quad.v0 = 0.3671875f;
            quad.v1 = 0.28515625f;
            quad.u1 = u - panel->sp;
            quad.x0 = panel->x + panel->jitter_x + 52.0f + 88.0f;
            quad.x1 = quad.x0 - panel->sp * 88.0f;
            quad.y0 = panel->y + panel->jitter_y + 51.5f;
            quad.y1 = quad.y0 - 4.0f;
            DrawQuad(&quad, 0.390625f);
            quad.u0 = u - 1.0f;
            quad.v0 = 0.4921875f;
            quad.v1 = 0.41015625f;
            quad.x0 = panel->x + panel->jitter_x + 52.0f;
            DrawQuad(&quad, 0.390625f);

            SetTexture(btlMenuTexList);
            njSetQuadTexture(i + 4, 0xFFFFFFFF);
            quad.u0 = quad.v0 = 0.0625f;
            quad.u1 = quad.v1 = 0.93359375f;
            quad.x0 = panel->x + panel->jitter_x + 0.0f - 4.0f;
            quad.x1 = quad.x0 + 48.0f + 8.0f;
            quad.y0 = panel->y + panel->jitter_y + 4.0f - 4.0f;
            quad.y1 = quad.y0 + 48.0f + 8.0f;
            DrawQuad(&quad, 0.3875969f);
            SetTexture(btlMenuTextures);
            style.scaleX = style.scaleY = 1.0f;
            style.angle = 0;
            style.flags = 0;
            if ((D_00164F70 & 0x1F000000) == 0x10000000 && unit->mark != 0) {
                njSetQuadTexture(2, 0xFFFFFFFF);
                style.scaleX = style.scaleY = 0.5f;
                BtlSpriteDraw(&style, &menuTacticsSprites[unit->mark], panel->x + panel->jitter_x + 80.0f,
                              panel->y + panel->jitter_y + 52.0f, 0.3875969f);
                style.scaleX = style.scaleY = 1.0f;
            }
            njSetQuadTexture(3, 0xFFFFFFFF);
            BtlSpriteDraw(&style, &btlCaptionGaugeLabels, panel->x + panel->jitter_x + 56.0f,
                          panel->y + panel->jitter_y + 8.0f, 0.3968254f);
            for (j_b = 0; j_b < 8; j_b++) {
                if (panel->icons[j_b].state != 0) {
                    style.scaleX = style.scaleY = panel->icons[j_b].scale;
                    njSetQuadTexture(1, ((u32) (panel->icons[j_b].level * 4278190080.0f) & 0xFF000000) | 0xFFFFFF);
                    BtlSpriteDraw(&style, &btlStatusIconSprites[j_b],
                                  panel->x + panel->jitter_x + 12.0f + panel->icons[j_b].value,
                                  panel->y + panel->jitter_y + 72.0f - (panel->icons[j_b].scale - 1.0f) * 8.0f,
                                  -1.0f / ((f32) j_b * 0.02f + -2.52f));
                }
            }
            style.scaleX = style.scaleY = 1.0f;
            SetTexture(&btlFxTexList);
            njSetQuadTexture(4, 0xFFFFFFFF);
            BtlSpriteDraw(&style, &D_001680F0, panel->x + panel->jitter_x + 52.0f,
                          panel->y + panel->jitter_y + 27.5f, 0.393700778f);
            BtlSpriteDraw(&style, &D_001680F0, panel->x + panel->jitter_x + 52.0f,
                          panel->y + panel->jitter_y + 39.5f, 0.393700778f);
            BtlSpriteDraw(&style, &D_001680F0, panel->x + panel->jitter_x + 52.0f,
                          panel->y + panel->jitter_y + 51.5f, 0.393700778f);
        }
    }
    njQuadTextureEnd();
    if (btlRageDisabled != 0) {
        return;
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 0xA);
    for (i = 0, panel = btlIpPanels, unit = D_00161B18_; i < 4; i++, panel++, unit++) {
        if (unit->state >= 2 && panel->state >= 0x10 && unit->models->id == 3) {
            v[0].z = v[3].z = v[2].z = v[1].z = 0.3846154f;
            switch (btlRageGaugeView.state) {
            case 0:
                for (j = 0; j < 2; j++) {
                    at = btlRageGaugeView.scroll + (f32) j * 4.0f;
                    if (8.0f < at) {
                        at -= 8.0f;
                    }
                    colour = UtilHsvToRgb((s32) ((0.9f - btlRageGaugeView.level * 0.8f + njSin(btlFrameCount << 8) * 0.1f) * 45056.0f + 1024.0f),
                                           1.0f, 0.75f);
                    v[3].colour = v[2].colour = colour;
                    func_00135F80(&v[2], panel, at, btlRageGaugeView.level * 0.6f);
                    left = 3.0f;
                    do {
                        v[0] = v[2];
                        v[1] = v[3];
                        step = njFraction(at);
                        if (step == 0.0f) {
                            step = 1.0f;
                        }
                        if (left <= step) {
                            step = left;
                        }
                        at -= step;
                        if (at < 0.0f) {
                            at += 8.0f;
                        }
                        left -= step;
                        alpha = left / 3.0f;
                        v[2].colour = (v[2].colour & 0xFFFFFF) | ((u32) (alpha * 4278190080.0f) & 0xFF000000);
                        v[3].colour = (v[3].colour & 0xFFFFFF)
                                      | ((u32) (alpha * 4278190080.0f * alpha * alpha * alpha) & 0xFF000000);
                        func_00135F80(&v[2], panel, at, btlRageGaugeView.level * 0.6f);
                        DrawStrip(v, 4, 1);
                    } while (0.0f < left);
                }
                break;
            case 1:
                stretch = btlRageGaugeView.level * btlRageGaugeView.level * 12.0f;
                v[2].colour = v[0].colour = 0xC0FFFF00;
                v[3].colour = v[1].colour = 0xFFFFFF;
                func_00135F80(&v[2], panel, 7.0f, stretch);
                for (j = 0; j < 8; j++) {
                    v[0] = v[2];
                    v[1] = v[3];
                    func_00135F80(&v[2], panel, (f32) j, stretch);
                    DrawStrip(v, 4, 1);
                }
                stretch = btlRageGaugeView.level * btlRageGaugeView.level * btlRageGaugeView.level * btlRageGaugeView.level * 12.0f;
                func_00135F80(&v[2], panel, 7.0f, stretch);
                for (j = 0; j < 8; j++) {
                    v[0] = v[2];
                    v[1] = v[3];
                    func_00135F80(&v[2], panel, (f32) j, stretch);
                    DrawStrip(v, 4, 1);
                }
                break;
            case 2:
            case 3:
                v[3].colour = v[1].colour = 0xFF0000;
                if (btlRageGaugeView.state == 2) {
                    stretch = njSin((btlFrameCount & 0x7F) * 160);
                    stretch = (stretch + stretch) * btlRageGaugeView.level;
                    colour = (((0x80 - (btlFrameCount & 0x7F)) * 0x1FE0000) & 0xFF000000) + 0xFF0000;
                } else {
                    stretch = 1.0f - btlRageGaugeView.level;
                    stretch = stretch * stretch * 10.0f + 2.0f;
                    colour = ((u32) (btlRageGaugeView.level * 4278190080.0f) & 0xFF000000) + 0xFF0000;
                }
                v[2].colour = v[0].colour = colour;
                func_00135F80(&v[2], panel, 7.0f, stretch);
                for (j = 0; j < 8; j++) {
                    v[0] = v[2];
                    v[1] = v[3];
                    func_00135F80(&v[2], panel, (f32) j, stretch);
                    DrawStrip(v, 4, 1);
                }
                if (btlRageGaugeView.state == 2) {
                    stretch = njSin(((btlFrameCount + 0x30) & 0x7F) * 160);
                    stretch = (stretch + stretch) * btlRageGaugeView.level;
                    colour = (((0x80 - ((btlFrameCount + 0x30) & 0x7F)) * 0x1FE0000) & 0xFF000000) + 0xFF0000;
                } else {
                    stretch = 1.0f - btlRageGaugeView.level;
                    stretch = stretch * stretch * stretch * stretch * 8.0f + 1.0f;
                    colour = ((u32) (btlRageGaugeView.level * 4278190080.0f) & 0xFF000000) + 0xFF0000;
                }
                v[2].colour = v[0].colour = colour;
                func_00135F80(&v[2], panel, 7.0f, stretch);
                for (j = 0; j < 8; j++) {
                    v[0] = v[2];
                    v[1] = v[3];
                    func_00135F80(&v[2], panel, (f32) j, stretch);
                    DrawStrip(v, 4, 1);
                }
                break;
            }
        }
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
}
