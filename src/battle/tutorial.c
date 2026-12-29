/* The tutorial battles: the lesson's script, the commands it allows, its window, spotlight and arrow (include/btl_tutorial.h). */
#pragma oldas
#include "common.h"
#include "btl_tutorial.h"
#include "btl_actor.h"
#include "slots.h"

#undef memFreeFn
#define memFreeFn ((void (*)(void *)) * (s32 *)memFreeSlot)
#undef njLoadPvrHeaderFn
#define njLoadPvrHeaderFn ((u32 * (*)(void *, s32 *, s32)) * (s32 *)njLoadPvrHeaderSlot)
#define Word(script) ((script)[0] + ((script)[1] << 8))
#define ASPECT (100.0f / 65.0f)
#define DrawQuad(quad) ((void (*)(Quad *, f32)) * (s32 *)njDrawQuadTextureSlot)(quad, ASPECT)
#define SetTexture(i, color) ((void (*)(s32, u32)) * (s32 *)njSetQuadTextureSlot)(i, color)
#define SetPane(pane) ((s32 (*)(void *)) * (s32 *)njSetTextureSlot)(pane)
#define SLOT(type, address) ((type)*(s32 *)(address))

typedef struct {
    s32 name;
    u8 unk4[0x28];
} Image;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Header;

typedef struct {
    u8 data[0x78];
} LessonStats;

typedef struct {
    u8 data[0x3C];
} LessonAttack;

typedef struct {
    s32 kind;
    u8 unk4[0x60];
    LessonStats unk64;
    LessonAttack unkDC;
    LessonAttack unk118;
    LessonAttack unk154;
    LessonAttack unk190;
    LessonAttack unk1CC;
} LessonEnemy;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 pressed;
    s32 unkC;
    s32 repeat;
    s32 released;
} Pad;

typedef struct {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} Quad;

typedef struct {
    f32 width;
    f32 unk4;
    f32 x;
    f32 y;
    f32 alpha;
} Box;

typedef struct {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
} Box14E528;

extern Actor btlEnemyUnits[];
extern LessonEnemy btlEnemies[8];
extern void ActorLoadEnemyStats(Actor *, void *);
extern s32 gSpecialBattle;
extern s32 btlUnit0State;
extern s32 btlUnit4State;
extern s32 btlPhase;
extern s32 BtlResultIsAtStep(s32 a, s32 b);
extern Pad btlPads;
extern Actor btlUnits[];
extern s32 btlPadPressed;
extern s32 dbgAiSkill;
extern void BtlFadeStart(s32 a, s32 b, s32 c, s32 d);
extern void BtlTextClear(s32 line, s32 length);
extern void BtlTargetMenuSetCost(s32 arg0);
extern s32 TextGlyphTextureLoad(s32 character, s32 line, s32 x);
extern s32 btlAbortStatus;
extern s32 btlSlowCounter;
extern void BtlResultExit(void);
extern u8 *btlMenuTextures;
extern s32 btlFrameCount;
extern void WindowDraw(Panel *);
extern void BtlTargetMenuGetPos(f32 *, f32 *);

void TutorialSpotlightDraw(TutorialSpotlight *focus);
void TutorialArrowDraw(TutorialArrow *arrow);

void TutorialLoad(void) {
    Image images[3];
    Header header1;
    Header header2;
    s32 magic1;
    s32 magic2;
    Tutorial *tutorial;
    s32 *pixels;
    u32 *flags;
    LessonEnemy *enemy;
    Actor *actor;
    s32 i;
    s32 j;

    gTutorial = 0;
    if (gSpecialBattle >= 0x65) {
        ((void (*)(s32)) * (s32 *)func_0029BA28_2Slot)(0);
        tutorial = BattleAlloc(0xE8);
        gTutorial = tutorial;
        if (ArchiveRead(2, 0xF, btlWorkBuffer) != 0) {
            tutorial->start = PackEntryCopy(btlWorkBuffer, gSpecialBattle - 0x65);
            pixels = ((s32 * (*)(s32)) * (s32 *)memAllocSlot)(0x8000);
            *pixels = 0;
            ((void (*)(void *, void *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                &images[0], pixels, 0x8902, 0x200, 0x20);
            tutorial->textures.count = 5;
            tutorial->textures.names = tutorial->names;
            ((s32 (*)(void *, void *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                tutorial->textures.names, &images[0], 0xF6, 0x40800000);
            ((void (*)(void *, void *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                &tutorial->names[1], &images[0], 0xF7, 0x40800000);
            ((void (*)(void *, void *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                &tutorial->names[2], &images[0], 0xF8, 0x40800000);
            ((void (*)(void *, void *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                &images[1], PackEntry(btlWorkBuffer, 5), 0, 0, 0);
            flags = njLoadPvrHeaderFn(&header1, &magic1, images[1].name);
            if (flags != 0) {
                flags -= 2;
                *flags |= 0x8000;
            }
            ((void (*)(void *, void *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                &tutorial->names[3], &images[1], 0, 0x40000000);
            ((void (*)(void *, void *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                &images[2], PackEntry(btlWorkBuffer, 6), 0, 0, 0);
            flags = njLoadPvrHeaderFn(&header2, &magic2, images[1].name);
            if (flags != 0) {
                flags -= 2;
                *flags |= 0x8000;
            }
            ((void (*)(void *, void *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                &tutorial->names[4], &images[2], 0, 0x40000000);
            ((s32 (*)(void *)) * (s32 *)njLoadTextureSlot)(&tutorial->textures);
            memFreeFn(pixels);
            enemy = btlEnemies;
            for (i = 0; i < 8; i++, enemy++) {
                if (enemy->kind != 0) {
                    enemy->unk64 = *(LessonStats *)PackEntry(btlWorkBuffer, 0xF - (gSpecialBattle - 0x65) * 2);
                    {
                        LessonAttack *source = (LessonAttack *)PackEntry(btlWorkBuffer, 0x10 - (gSpecialBattle - 0x65) * 2);

                        enemy->unkDC = source[0];
                        enemy->unk118 = source[1];
                        enemy->unk154 = source[2];
                        enemy->unk190 = source[3];
                        enemy->unk1CC = source[4];
                    }
                }
            }
            actor = btlEnemyUnits;
            for (j = 7; j >= 0; j--, actor++) {
                if (actor->life > 0) {
                    ActorLoadEnemyStats(actor, actor->data);
                }
            }
            tutorial->step = 0;
            tutorial->window = 0;
            tutorial->spotlight.kind = 0;
            tutorial->arrow.flags = 0;
            tutorial->delay = 0;
        }
    }
}

void TutorialRelease(void) {
    if (gTutorial != 0) {
        (*(s32 (**)(void *))njReleaseTextureSlot)(&gTutorial->textures);
    }
}

void TutorialStart(void) {
    Tutorial *tutorial = gTutorial;
    Panel *panel;
    TutorialSpotlight *spotlight;

    tutorial->x = 60.0f;
    tutorial->y = 64.0f;
    tutorial->step = 1;
    tutorial->closing = 0;
    tutorial->width = 0;
    tutorial->line = 0;
    tutorial->hold = 0;
    tutorial->allowed = 8;
    tutorial->prompt = 0;
    tutorial->chosen = 8;
    tutorial->script = tutorial->start;
    tutorial->panel.width = 520.0f;
    panel = &tutorial->panel;
    panel->height = 86.0f;
    panel->z = -1.15f;
    panel->alpha = 0.0f;
    panel->kind = 0;
    panel->top[0].color = panel->top[1].color = 0xE0000020;
    panel->bottom[0].color = panel->bottom[1].color = 0xA04020A0;
    spotlight = &tutorial->spotlight;
    spotlight->timer = 0;
    spotlight->fromAlpha = spotlight->toAlpha = panel->alpha;
    spotlight->from.x = 320.0f;
    spotlight->from.y = 240.0f;
    spotlight->to.x = 320.0f;
    spotlight->to.y = 240.0f;
    spotlight->to.halfWidth = spotlight->from.halfWidth = 400.0f;
    spotlight->to.halfHeight = spotlight->from.halfHeight = 400.0f;
}

/* What a tutorial script waits for. */
s32 TutorialCondition(u32 condition) {
    switch (condition) {
    case 0:
        if (btlUnit0State == 0x81) {
            return 1;
        }
        break;
    case 1:
        if (btlUnit0State != 0x81) {
            return 1;
        }
        break;
    case 2:
        if (btlUnit4State < 0x80) {
            return 1;
        }
        break;
    case 3:
        if (btlPhase == 2 && BtlResultIsAtStep(2, 0) != 0) {
            return 1;
        }
        break;
    case 4:
        if (btlPhase == 2 && BtlResultIsAtStep(3, 0) != 0) {
            return 1;
        }
        break;
    case 5:
        if (btlUnit0State < 0x80) {
            return 1;
        }
        break;
    case 6:
        if (gTutorial->chosen != 8) {
            return 1;
        }
        break;
    }
    return 0;
}

static inline s32 ReadWord(Tutorial *t) {
    s32 value = Word(t->script);

    t->script += 2;
    return value;
}

/* Runs the tutorial's script up to the next point it has to wait. */
void TutorialStep(void) {
    Tutorial *t = gTutorial;

    for (;;) {
        switch (*t->script) {
        case 0:
            if (t->script[1] != 0) {
                t->script--;
                break;
            }
            if (t->closing == 0) {
                BtlFadeStart(1, 0, 0xFF000000, 0x3C);
                t->closing = 0x3C;
            }
            return;
        case 2:
            t->step++;
            if (t->window < 2) {
                t->window = 2;
                t->panel.alpha = 0.0f;
                t->line = 0;
                t->width = 0;
                BtlTextClear(0, 0x200);
                BtlTextClear(1, 0x200);
                BtlTextClear(2, 0x200);
                t->script += 2;
                return;
            }
            t->window = 1;
            btlPads.released = 0;
            btlPads.repeat = 0;
            btlPads.pressed = 0;
            t->panel.alpha = 1.0f;
            t->hold = 0;
            break;
        case 0x17:
            t->script += 2;
            t->x = ReadWord(t);
            t->y = Word(t->script);
            break;
        case 0x1A:
            if (!(btlPadPressed & 4)) {
                t->prompt = 2;
                return;
            }
            t->line = 0;
            t->width = 0;
            BtlTextClear(0, 0x200);
            BtlTextClear(1, 0x200);
            BtlTextClear(2, 0x200);
            t->prompt = 0;
            break;
        case 0x1B:
            if (!(btlPadPressed & 4)) {
                t->prompt = 1;
                return;
            }
            t->prompt = 0;
            break;
        case 0x1F:
            if (t->width > 0) {
                t->width = 0;
                t->line++;
            }
            break;
        case 0x16:
            t->script += 4;
            switch (*(t->script - 2) + (*(t->script - 1) << 8)) {
            case 0:
                t->allowed = Word(t->script);
                break;
            case 1:
                if (!TutorialCondition(Word(t->script))) {
                    t->script -= 4;
                    return;
                }
                t->step++;
                break;
            case 2: {
                s32 hold = Word(t->script);

                switch (hold) {
                case 0:
                    t->hold = 0;
                    break;
                case 1:
                    t->hold = hold;
                    break;
                case 2:
                    t->hold = hold;
                    break;
                }
                break;
            }
            case 3: {
                TutorialSpotlight *spotlight = &t->spotlight;
                f32 blend;

                spotlight->toAlpha = (spotlight->toAlpha - spotlight->fromAlpha) * (spotlight->timer * 0.0625f) + spotlight->fromAlpha;
                blend = (njCos(spotlight->timer << 11) + 1.0f) * 0.5f;
                spotlight->from.x = (spotlight->to.x - spotlight->from.x) * blend + spotlight->from.x;
                spotlight->from.y = (spotlight->to.y - spotlight->from.y) * blend + spotlight->from.y;
                spotlight->from.halfWidth = (spotlight->to.halfWidth - spotlight->from.halfWidth) * blend + spotlight->from.halfWidth;
                spotlight->from.halfHeight = (spotlight->to.halfHeight - spotlight->from.halfHeight) * blend + spotlight->from.halfHeight;
                switch (Word(t->script)) {
                case 0:
                    spotlight->kind = 1;
                    spotlight->timer = 0x10;
                    spotlight->to.halfWidth = spotlight->from.halfWidth * 2.0f;
                    spotlight->fromAlpha = 0.0f;
                    spotlight->to.halfHeight = spotlight->from.halfHeight * 2.0f;
                    t->script += 8;
                    break;
                case 1:
                    spotlight->kind = 2;
                    t->script += 2;
                    spotlight->timer = 0x10;
                    spotlight->fromAlpha = 1.0f;
                    spotlight->to.x = ReadWord(t);
                    spotlight->to.y = ReadWord(t);
                    spotlight->to.halfWidth = ReadWord(t);
                    spotlight->to.halfHeight = Word(t->script);
                    break;
                default:
                    t->script += 8;
                    break;
                }
                break;
            }
            case 4: {
                TutorialArrow *arrow = &t->arrow;
                s32 kind = Word(t->script);

                arrow->flags = kind;
                if ((kind & 0xFF00) == 0x100) {
                    BtlTargetMenuSetCost((kind & 0xF0) >> 4);
                    t->script += 4;
                } else {
                    t->script += 2;
                    arrow->x = ReadWord(t);
                    arrow->y = Word(t->script);
                }
                break;
            }
            case 5:
                dbgAiSkill = Word(t->script);
                break;
            case 6:
                t->delay = ReadWord(t) - 1;
                return;
            }
            break;
        default: {
            s32 character;

            if (t->script[1] >= 0xF0) {
                character = t->script[1];
                character = t->script[0] | (character <<= 8); /* matching quirk */
                t->script += 2;
            } else {
                character = *t->script++;
            }
            t->width += TextGlyphTextureLoad(character, t->line, t->width);
            return;
        }
        }
        t->script += 2;
    }
}

s32 TutorialAllowChoice(s32 value) {
    Tutorial *tutorial = gTutorial;
    s32 allowed = tutorial->allowed;

    if (allowed >= 8 || value == allowed) {
        tutorial->chosen = value;
        return 1;
    }
    return 0;
}

void TutorialUpdate(void) {
    Tutorial *tutorial = gTutorial;
    s32 i;
    if (tutorial == 0) {
        return;
    }
    if (tutorial->step <= 0) {
        return;
    }
    (*(void (**)(void *))njSetTextureSlot)(&tutorial->textures);
    if (tutorial->window == 2) {
        tutorial->panel.alpha += 0.125f;
        if (tutorial->panel.alpha >= 1.0f) {
            tutorial->panel.alpha = 1.0f;
            tutorial->window = 3;
        }
        tutorial->panel.width = njSin(tutorial->panel.alpha * 16384.0f) * 520.0f;
    } else {
        if (tutorial->window == 1) {
            tutorial->panel.alpha -= 0.125f;
            if (tutorial->panel.alpha <= 0.0f) {
                tutorial->panel.alpha = 0.0f;
                tutorial->window = 0;
            }
            tutorial->panel.width = njSin(tutorial->panel.alpha * 16384.0f) * 520.0f;
        }
        if (tutorial->delay <= 0) {
            TutorialStep();
        } else {
            tutorial->delay--;
        }
    }
    if (tutorial->window >= 2) {
        btlPads.released = 0;
        btlPads.repeat = 0;
        btlPads.pressed = 0;
    }
    if (tutorial->hold == 2) {
        btlSlowCounter = 1;
    }
    if (tutorial->hold == 1) {
        Actor *unit = btlUnits;
        for (i = 0; i < 12; i++, unit++) {
            unit->halted = 1;
        }
    }
    if (tutorial->spotlight.kind != 0) {
        TutorialSpotlight *spotlight = &tutorial->spotlight;

        if (spotlight->timer > 0 && --spotlight->timer <= 0) {
            switch (tutorial->spotlight.kind) {
            case 2:
                tutorial->spotlight.kind = 3;
                break;
            case 1:
                spotlight->to.x = 320.0f;
                spotlight->to.y = 240.0f;
                tutorial->spotlight.kind = 0;
                spotlight->fromAlpha = 0.0f;
                spotlight->to.halfHeight = spotlight->to.halfWidth = 400.0f;
                break;
            }
        }
    }
    tutorial->chosen = 8;
    if (tutorial->closing > 0) {
        btlPads.released = 0;
        btlPads.repeat = 0;
        btlPads.pressed = 0;
        if ((--tutorial->closing) <= 0) {
            sdStop(0x7E);
            njWaitVSync();
            njWaitVSync();
            njWaitVSync();
            BtlResultExit();
            btlAbortStatus = 1;
            tutorial->step = 0;
        }
    }
}

/* Draws the tutorial's window, its three lines of text and the cursor. */
void TutorialDraw(void) {
    Tutorial *tutorial = gTutorial;
    Quad quad;
    Panel *box;
    u32 color;
    f32 swing;

    if (tutorial == NULL) {
        return;
    }
    SetPane(&tutorial->textures);
    if (tutorial->spotlight.kind != 0) {
        TutorialSpotlightDraw(&tutorial->spotlight);
    }
    if (tutorial->arrow.flags & 1) {
        TutorialArrowDraw(&tutorial->arrow);
    }
    if (tutorial->window == 0) {
        return;
    }
    tutorial->panel.x = tutorial->x + ((640.0f - tutorial->panel.width) * 0.5f - 60.0f);
    tutorial->panel.y = tutorial->y;
    box = &tutorial->panel;
    WindowDraw(box);
    if (tutorial->window == 2) {
        return;
    }
    SetPane(&tutorial->textures);
    ((void (*)(s32)) * (s32 *)njQuadTextureStartSlot)(1);
    color = ((s32)(box->alpha * 255.0f) << 24) | 0xFFFFFF;
    SetTexture(0, color);
    quad.u0 = 0.0f;
    quad.v0 = 0.0f;
    quad.u1 = 0.984375f;
    quad.v1 = 0.75f;
    quad.x0 = box->x + 8.0f;
    quad.x1 = quad.x0 + 504.0f;
    quad.y0 = box->y + 4.0f;
    quad.y1 = quad.y0 + 24.0f;
    DrawQuad(&quad);
    SetTexture(1, color);
    quad.y0 += 26.0f;
    quad.y1 = quad.y0 + 24.0f;
    DrawQuad(&quad);
    SetTexture(2, color);
    quad.y0 += 26.0f;
    quad.y1 = quad.y0 + 24.0f;
    DrawQuad(&quad);
    if (tutorial->prompt != 0) {
        SetPane(btlMenuTextures);
        SetTexture(1, color);
        if (tutorial->prompt == 1) {
            quad.u0 = 0.2109375f;
            quad.v0 = 0.8203125f;
            quad.u1 = 0.33203125f;
            quad.v1 = 0.94140625f;
        } else {
            quad.u0 = 0.2109375f;
            quad.v0 = 0.8203125f;
            quad.u1 = 0.33203125f;
            quad.v1 = 0.94140625f;
        }
        swing = njSin(btlFrameCount * 0x600) * 16.0f;
        quad.x0 = box->x + tutorial->width + 8.0f + 16.0f - swing;
        quad.y0 = box->y + tutorial->line * 26.0f + 4.0f;
        quad.x1 = quad.x0 + 2.0f * swing;
        quad.y1 = quad.y0 + 32.0f;
        DrawQuad(&quad);
    }
    ((void (*)(void)) * (s32 *)njQuadTextureEndSlot)();
}

void TutorialSpotlightDraw(TutorialSpotlight *focus) {
    Quad quad;
    u32 color;
    f32 x;
    f32 y;
    f32 halfWidth;
    f32 halfHeight;
    SLOT(void (*)(s32), 0x100A68)(1);
    SLOT(void (*)(s32), 0x100884)(1);
    color = 0xA0FFFFFF;
    if (focus->timer > 0) {
        color = 0xFFFFFF;
        color = ((s32)(((focus->toAlpha - focus->fromAlpha) * (focus->timer * 0.0625f) + focus->fromAlpha) * 160.0f) << 24) | color;
    }
    SLOT(void (*)(s32, u32), 0x1009F4)(3, color);
    if (focus->timer <= 0) {
        x = focus->to.x;
        y = focus->to.y;
        halfWidth = focus->to.halfWidth;
        halfHeight = focus->to.halfHeight;
    } else {
        f32 t = (SLOT(f32 (*)(s32), 0x100598)(focus->timer << 11) + 1.0f) * 0.5f;
        x = ((focus->to.x - focus->from.x) * t) + focus->from.x;
        y = ((focus->to.y - focus->from.y) * t) + focus->from.y;
        halfWidth = ((focus->to.halfWidth - focus->from.halfWidth) * t) + focus->from.halfWidth;
        halfHeight = ((focus->to.halfHeight - focus->from.halfHeight) * t) + focus->from.halfHeight;
    }
    quad.x0 = quad.y0 = 0.0f;
    quad.u0 = quad.v0 = 0.0625f;
    quad.u1 = quad.v1 = 0.1875f;
    quad.x1 = 640.0f;
    quad.y1 = y - halfHeight;
    SLOT(void (*)(Quad *, f32), 0x100600)(&quad, 100.0f / 127.0f);
    quad.y0 = y + halfHeight;
    quad.y1 = 480.0f;
    SLOT(void (*)(Quad *, f32), 0x100600)(&quad, 100.0f / 127.0f);
    quad.x0 = 0.0f;
    quad.x1 = x - halfWidth;
    quad.y0 = y - halfHeight;
    quad.y1 = y + halfHeight;
    SLOT(void (*)(Quad *, f32), 0x100600)(&quad, 100.0f / 127.0f);
    quad.x1 = 640.0f;
    quad.x0 = x + halfWidth;
    SLOT(void (*)(Quad *, f32), 0x100600)(&quad, 100.0f / 127.0f);
    quad.x0 = x - halfWidth;
    quad.x1 = x;
    quad.y1 = y;
    quad.y0 = y - halfHeight;
    quad.u0 = quad.v0 = 0.25f;
    quad.u1 = quad.v1 = 0.984375f;
    SLOT(void (*)(Quad *, f32), 0x100600)(&quad, 100.0f / 127.0f);
    quad.y0 = y + halfHeight;
    SLOT(void (*)(Quad *, f32), 0x100600)(&quad, 100.0f / 127.0f);
    quad.x0 = x + halfWidth;
    SLOT(void (*)(Quad *, f32), 0x100600)(&quad, 100.0f / 127.0f);
    quad.y0 = y - halfHeight;
    SLOT(void (*)(Quad *, f32), 0x100600)(&quad, 100.0f / 127.0f);
    SLOT(void (*)(void), 0x100880)();
    SLOT(void (*)(s32), 0x100A68)(0);
}

/* Draws a bobbing 64-pixel marker at a point of the screen. */
void TutorialArrowDraw(TutorialArrow *arrow) {
    Box14E528 box;
    f32 colour[4];

    njQuadTextureStart(1);
    njSetQuadTexture(4, 0xFFFFFFFF);
    colour[0] = colour[3] = 0.0f;
    colour[2] = colour[1] = 0.99609375f;
    switch (arrow->flags & 0xFF00) {
    case 0:
        box.x0 = arrow->x;
        box.y0 = arrow->y;
        break;
    case 0x100:
        BtlTargetMenuGetPos(&box.x0, &box.y0);
        break;
    }
    box.x0 -= 46.0f;
    box.x1 = box.x0 + 64.0f;
    if (arrow->flags & 2) {
        if (arrow->flags & 4) {
            box.y0 += (f32)(~btlFrameCount & 0xF);
        }
        box.y1 = box.y0 + 64.0f;
    } else {
        if (arrow->flags & 4) {
            box.y0 -= (f32)(~btlFrameCount & 0xF);
        }
        box.y1 = box.y0 - 64.0f;
    }
    (*(void (**)(Box14E528 *, f32))njDrawQuadTextureSlot)(&box, 1.5384615659713745f);
    njQuadTextureEnd();
}
