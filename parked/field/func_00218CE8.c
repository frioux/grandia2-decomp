/* score 45 - same size, a few registers or instructions in another order */
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S249470;

typedef struct {
    u8 pad0[0x2C];
} S218CE8Pad;

typedef struct {
    u8 pad0[3];
    u8 flags;
    u8 pad4[0x24];
    f32 unk28;
    u8 pad2C[0x10];
    f32 unk3C;
} S218CE8Light;

typedef struct {
    u8 pad0[0x30];
    f32 color[3];
    u8 pad3C[8];
    f32 intensity;
} S218CE8;

extern S218CE8 *D_0024945C;
extern S249470 D_00249470;
extern S249470 D_00249460;
extern f32 D_0023AF48;
extern f32 D_0023AF40;
extern f32 D_0023AF44;
extern f32 D_0023AF3C;
extern f32 D_0023AF38;
extern f32 D_0023AF34;
extern u8 D_0023AF17;
extern void func_00219120(void);
extern void func_00218E68(void);

void func_00218CE8(void) {
    S218CE8Light *light;
    f32 *q;

    (*(void (**)(f32, f32, f32))0x1004D0)(D_0024945C->color[0] * D_0024945C->intensity,
        D_0024945C->color[1] * D_0024945C->intensity, D_0024945C->color[2] * D_0024945C->intensity);
    (*(void (**)(s32))0x1004E8)(4);
    (*(void (**)(s32))0x10051C)(4);
    (*(void (**)(void))0x103308)();
    (*(void (**)(s32))0x103364)(4);
    (*(void (**)(s32))0x103350)(1);
    (*(void (**)(s32))0x103394)(0);
    q = &D_00249470.x;
    q++;
    (*(void (**)(f32, f32, f32))0x103384)(D_00249470.x, *q++, *q);
    (*(void (**)(s32))0x10335C)(0);
    q = &D_00249460.x;
    q++;
    (*(void (**)(f32, f32, f32))0x103388)(D_00249460.x, *q++, *q);
    light = (S218CE8Light *)((u8 *)D_0024945C + 8);
    D_0023AF3C = 0.0f;
    {
        f32 g = light->unk28;

        D_0023AF48 = g;
        D_0023AF40 = g;
        D_0023AF44 = g;
    }
    D_0023AF38 = 0.0f;
    D_0023AF34 = 0.0f;
    if (light->flags & 1) {
        D_0023AF38 = D_0023AF3C = light->unk3C;
    }
    light = (S218CE8Light *)((u8 *)D_0024945C + 0x50);
    if (light->flags & 1) {
        D_0023AF34 = light->unk3C;
    }
    D_0023AF17 = 0;
    func_00219120();
    func_00218E68();
}
