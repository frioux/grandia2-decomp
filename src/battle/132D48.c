#include "common.h"

extern s32 SePlay(s32, s32);

typedef struct {
    u8 pad0[4];
    s32 bounces;
    u8 pad8[8];
    f32 velocity;
    u8 pad14[4];
    f32 height;
} Bouncer;

/* A value that falls, bounces back at a quarter of the speed and comes to
 * rest at 0.1, with sound 9 on the first landing. */
void func_00132D48(Bouncer *b) {
    f32 height = b->height;
    f32 velocity = b->velocity;

    if (height != 0.1f || velocity != 0.0f) {
        f32 fallen = velocity - 1.0f;
        f32 next = height + fallen;

        b->velocity = fallen;
        b->height = next;
        if (next <= 0.1f) {
            f32 rebound;

            if (b->bounces == 0) {
                SePlay(9, 0);
                b->bounces++;
            }
            rebound = b->velocity * -0.25f;
            b->velocity = rebound;
            if (rebound <= 1.0f) {
                b->height = 0.1f;
                b->velocity = 0.0f;
            } else {
                b->height = 0.2f - b->height;
            }
        }
    }
}

typedef struct {
    f32 unk0;
    s32 unk4;
    f32 unk8;
    f32 unkC;
    f32 ambient[3];         /* +0x10, the middle one scales by unk0 */
    f32 unk1C;
    u8 pad20[0x1C];
    f32 direction[3];       /* +0x3C */
} Light00132E38;

typedef struct {
    s32 id;
    u8 pad4[0x10];
    f32 x, y, z;            /* +0x14 */
} Unit00132E38;

typedef struct {
    u8 pad0[8];
    f32 x, y, z;
} Model00132E38;

typedef struct {
    u8 pad0[0x40];
    u32 colour[3];
} View00132E38;

extern Light00132E38 D_00164B50;
extern Model00132E38 *D_0016F560[];
extern u8 D_00161AC8[];
extern f32 D_00164E58[];
extern View00132E38 D_001655E8;
extern void *D_0016F558;
extern void DrawViewSet(s32);

/* Draws the model of a unit with the stage's lights, and its shadow. */
void func_00132E38(Unit00132E38 *unit) {
    f32 direction[4];
    Model00132E38 *model;

    (*(s32 (**)(void *))0x100A14)(D_0016F558);
    (*(void (**)(f32, f32, f32))0x100510)(D_00164B50.ambient[1], D_00164B50.ambient[2], D_00164B50.unk1C);
    (*(void (**)(f32, f32))0x100514)(D_00164B50.ambient[0] * D_00164B50.unk0, D_00164B50.unk8);
    (*(s32 (**)(s32, f32 *, f32 *))0x100428)(0, D_00164B50.direction, direction);
    (*(void (**)(f32, f32, f32))0x10050C)(direction[0], direction[1], direction[2]);
    model = D_0016F560[unit->id];
    model->x = unit->x;
    model->y = unit->y;
    model->z = unit->z;
    (*(void (**)(Model00132E38 *))0x10054C)(model);
    (*(s32 (**)(void *))0x100A14)(D_00161AC8);
    (*(s32 (**)(void))0x10087C)();
    (*(void (**)(s32, f32 *))0x1007E8)(0, D_00164E58);
    (*(void (**)(f32, f32, f32))0x1004DC)((f32)(D_001655E8.colour[0] >> 16) * 0.00390625f,
                                          (f32)(D_001655E8.colour[1] >> 8) * 0.00390625f,
                                          (f32)D_001655E8.colour[2] * 0.00390625f);
    (*(void (**)(f32, f32))0x1004E0)(0.0f, 1.0f);
    (*(void (**)(f32, f32, f32))0x1004D8)(0.0f, 0.0f, 1.0f);
    (*(void (**)(Model00132E38 *))0x100478)(D_0016F560[unit->id]);
    (*(void (**)(void))0x10080C)();
    DrawViewSet(0);
}
