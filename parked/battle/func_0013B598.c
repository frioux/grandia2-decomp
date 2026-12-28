/* Parked: score 3145, 4 bytes longer. The gate: models, menu of eight panels, cursor; real C, register and stack choices differ. */
#include "common.h"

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
    f32 sz;
    f32 sy;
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

extern Gate *D_001703A0;
extern void *D_001703A4;
extern Model *D_001703A8;
extern void *D_001703AC;
extern Model *D_001703B0;
extern void *D_001703B4;
extern Model *D_001703B8;
extern Unit D_00161B18[];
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

#define Texture (*(s32 (**)(void *))0x100A14)
#define ModelColor (*(void (**)(f32, f32, f32))0x1004DC)
#define ModelBlend (*(void (**)(f32, f32))0x1004E0)
#define ModelLight (*(void (**)(f32, f32, f32))0x1004D8)
#define Cos (*(f32 (**)(s32))0x100A44)
#define DrawModel (*(void (**)(Model *))0x100478)
#define SetBank (*(void (**)(s32))0x100A68)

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
    s32 i_n1;
    f32 t;
    f32 wave;
    f32 v;
    Ground *spot;

    if (D_001703A0 == 0) {
        return;
    }
    if (D_001703A0->kind == 0x45) {
        Texture(D_001703AC);
        ModelColor(1.0f, 1.0f, 1.0f);
        ModelBlend(0.0f, 1.0f);
        ModelLight(1.0f, 0.0f, 0.0f);
        model = D_001703B8;
        spot = &D_001703A0->spots[D_001703A0->spot];
        model->y = 0.0f;
        model->x = spot->x;
        model->z = spot->z;
        model->angle = D_001703A0->timer * 0x555;
        D_001703B8->sy = Cos(model->angle) * 0.1f + 1.0f;
        D_001703B8->sz = D_001703B8->sx = -Cos(D_001703B8->angle) * 0.05f + 1.0f;
        DrawModel(D_001703B8);
        D_001703B8->angle = 0;
        D_001703B8->sy = D_001703B8->sz = D_001703B8->sx = 1.0f;
        ModelBlend(0.0f, 0.0f);
        for (i = 0; i < 5; i++) {
            if (i != D_001703A0->spot) {
                D_001703B8->x = D_001703A0->spots[i].x;
                D_001703B8->z = D_001703A0->spots[i].z;
                DrawModel(D_001703B8);
            }
        }
        DrawViewSet(0);
    } else if ((D_001703A0->kind & 0x40) && D_001703A0->closing < 13) {
        unit = &D_00161B18[D_001703A0->command->target];
        if (unit->id < 4) {
            Texture(D_001703AC);
            model = D_001703A8;
        } else {
            Texture(D_001703B4);
            model = D_001703B0;
        }
        ModelColor(1.0f, 1.0f, 1.0f);
        ModelBlend(0.0f, 1.0f);
        ModelLight(1.0f, 0.0f, 0.0f);
        model->x = unit->position.x + unit->offset.x;
        model->y = func_00118688(unit->id);
        model->z = unit->position.z + unit->offset.z;
        t = D_001703A0->timer & 0x1F;
        if (t < 8.0f) {
            v = (8.0f - t) * 0.125f;
            wave = v * v * 0.25f - 0.25f;
        } else if (t < 16.0f) {
            v = (t - 8.0f) * 0.125f;
            wave = v * v * 0.25f - 0.25f;
        } else {
            if (t < 24.0f) {
                v = 24.0f - t;
            } else {
                v = t - 24.0f;
            }
            v *= 0.125f;
            wave = v * v * -0.25f + 0.25f;
        }
        model->sz = wave + 1.0f;
        model->sx = wave + 1.0f;
        model->sy = 1.0f - wave;
        DrawModel(model);
        DrawViewSet(0);
    }
    SetBank(0);
    if (D_001703A0->ring != 0) {
        if (D_001703A0->ringKind == 0) {
            func_0013C110();
        } else {
            func_0013CB10();
        }
    }
    if (D_001703A0->kind != 0x10) {
        return;
    }
    (*(void (**)(void))0x10087C)();
    view.distance = 200.0f;
    view.width = 640.0f;
    view.height = 480.0f;
    view.x = D_001703A0->window.x;
    view.y = D_001703A0->window.y;
    func_0010E170(&view);
    (*(void (**)(Object *))0x10070C)(&object);
    (*(void (**)(Object *, s32))0x100960)(&object, 0x6000);
    (*(void (**)(Object *, f32, f32, f32))0x100A78)(&object, 0.0f, 0.0f, 16.0f);
    (*(void (**)(Object *, s32))0x1008F8)(&object, (D_001703A0->angle - 0x1010) & 0xFFFF);
    (*(void (**)(Object *, s32))0x100900)(&object, D_001703A0->tilt);
    (*(void (**)(Object *, f32, f32, f32))0x1007FC)(&object, 0.0f, 0.0f, 0.0f);
    if (((D_001703A0->angle - 0x5010) & 0xFFFF) <= 0x8000) {
        (*(void (**)(Object *, s32))0x1008F0)(&object, 0x8000);
    }
    (*(void (**)(Object *))0x10095C)(&object);
    sprite.texture = D_00161AD4;
    sprite.frames = D_001689A0;
    sprite.sx = 1.0f;
    sprite.y = 3.0f;
    sprite.unk14 = 0;
    sprite.sy = 1.0f;
    for (i_n1 = 0; i_n1 < 8; i_n1++) {
        if (i_n1 & 1) {
            if (i_n1 & 2) {
                sprite.x = -4.0f;
            } else {
                sprite.x = 4.0f;
            }
            sprite.z = 0.0f;
        } else {
            sprite.x = 0.0f;
            if (i_n1 & 2) {
                sprite.z = -4.0f;
            } else {
                sprite.z = 4.0f;
            }
        }
        if (i_n1 == 4) {
            sprite.y = -3.0f;
        }
        if (i_n1 == D_001703A0->selected && D_001703A0->busy == 0 && D_001703A0->unk24 == 0 && D_001703A0->pulse >= 0.0f) {
            (*(void (**)(s32, Sprite *, Vec *))0x10083C)(0, &sprite, &vector);
            if (D_001703A0->marked == i_n1) {
                D_001703A0->mark.x = vector.x;
                D_001703A0->mark.y = vector.y;
            }
            D_001703A0->cursor.x = sprite.x = vector.x;
            D_001703A0->cursor.y = sprite.y = vector.y;
            t = D_001703A0->pulse;
            if (!(t < 8.0f)) {
                t = 16.0f - t;
            }
            sprite.sx = t + 16.0f;
            sprite.sy = t + 16.0f;
            if (i_n1 == 7 && D_001703A0->noEscape != 0) {
                func_0010DFD8(&sprite, 8, 0x32, -1.6f);
            } else {
                func_0010DFD8(&sprite, i_n1, 0x32, -1.6f);
                if (i_n1 < 4) {
                    sprite.y = 3.0f;
                } else {
                    sprite.y = -3.0f;
                }
                sprite.sx = 1.0f;
                sprite.sy = 1.0f;
            }
        } else {
            if (i_n1 == 7 && D_001703A0->noEscape != 0) {
                (*(void (**)(Sprite *, s32, s32))0x100618)(&sprite, 8, 0x12);
            } else {
                (*(void (**)(Sprite *, s32, s32))0x100618)(&sprite, i_n1, 0x12);
            }
            if (D_001703A0->marked == i_n1) {
                (*(void (**)(s32, Sprite *, Point *))0x10083C)(0, &sprite, &second);
                D_001703A0->mark.x = second.x;
                D_001703A0->mark.y = second.y;
            }
            if (i_n1 == D_001703A0->selected) {
                (*(void (**)(s32, Sprite *, Point *))0x10083C)(0, &sprite, &third);
                D_001703A0->cursor.x = third.x;
                D_001703A0->cursor.y = third.y;
            }
        }
    }
    (*(void (**)(f32, f32, f32))0x10334C)(0.2f, 0.2f, 0.2f);
    (*(void (**)(s32))0x103364)(1);
    vector.x = 0.0f;
    vector.y = -0.3f;
    vector.z = 0.8f;
    (*(void (**)(Vec *))0x100AA4)(&vector);
    (*(void (**)(f32, f32, f32))0x103390)(vector.x, vector.y, vector.z);
    (*(void (**)(s32, f32, f32, f32))0x10336C)(1, 1.0f, 1.0f, 1.0f);
    (*(void (**)(s32, s32))0x10337C)(1, 0);
    (*(void (**)(s32, f32))0x103380)(1, 1.0f);
    (*(void (**)(s32, f32))0x103368)(1, 1.0f);
    (*(void (**)(s32))0x103350)(0);
    (*(void (**)(s32))0x103394)(0);
    (*(void (**)(void))0x103370)();
    (*(void (**)(void *))0x103304)(D_001703A4);
    SetBank(0);
    full.distance = 500.0f;
    full.width = 640.0f;
    full.height = 480.0f;
    full.x = 320.0f;
    full.y = 240.0f;
    func_0010E170(&full);
    (*(void (**)(void))0x10080C)();
    (*(void (**)(u8 *))0x10095C)(D_00165738);
    if (D_001703A0->timer >= 16) {
        (*(void (**)(s32))0x100884)(1);
        Texture(D_00161AC0);
        (*(void (**)(s32, u32))0x1009F4)(3, 0xFFFFFFFF);
        scale.sy = 1.0f;
        scale.sx = 1.0f;
        scale.unk8 = 0;
        scale.unkC = 0;
        func_00118B08(&scale, &D_00168A58[D_001703A0->selected], D_001703A0->window.x + 64.0f, D_001703A0->window.y + 56.0f, 0.625f);
        (*(void (**)(void))0x100880)();
        (*(void (**)(s32, s32))0x100588)(0, 8);
        (*(void (**)(s32, s32))0x100588)(1, 10);
        quad[0].color = 0xFFA0A0C0;
        quad[1].color = 0xFF000070;
        quad[2].color = 0xFF000070;
        quad[0].x = D_001703A0->cursor.x + 20.0f;
        quad[0].y = D_001703A0->cursor.y + 20.0f;
        quad[1].x = D_001703A0->window.x + 64.0f;
        quad[2].x = D_001703A0->window.x + 64.0f + D_00168A58[D_001703A0->selected].width;
        quad[2].y = quad[1].y = D_001703A0->window.y + 56.0f + D_00168A58[D_001703A0->selected].height;
        quad[0].z = quad[1].z = quad[2].z = 0.617284f;
        (*(s32 (**)(Vertex *, s32, s32))0x1005E4)(quad, 3, 1);
        (*(s32 (**)(s32, s32))0x100588)(0, 8);
        (*(void (**)(s32, s32))0x100588)(1, 6);
    }
}
