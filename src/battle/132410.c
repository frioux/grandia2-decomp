#include "common.h"
#include "battle.h"

extern void BattleFree(void *);
extern void BtlDropCoinsUpdate();
extern void func_00132D48(void *);
extern void *D_16F528;

void func_00132410(void) {
    f32 temp_f0;
    s32 temp_v0;
    s32 var_s1;
    void **var_s0;
    void *temp_a0;
    void *temp_v0_2;
    void *temp_v1;
    var_s1 = 7;
    var_s0 = &D_16F528;
    do {
        temp_v1 = *var_s0;
        var_s1 -= 1;
        if (temp_v1 != 0) {
            if ((*((s32 *) (((u8 *) temp_v1) + 0))) < 3) {
                BtlDropCoinsUpdate(temp_v1);
            } else {
                func_00132D48(temp_v1);
            }
            temp_a0 = *var_s0;
            temp_v0 = (*((s32 *) (((u8 *) temp_a0) + 8))) + 1;
            *((s32 *) (((u8 *) temp_a0) + 8)) = temp_v0;
            if (temp_v0 >= 0xE0) {
                temp_f0 = (*((f32 *) (((u8 *) temp_a0) + 0xC))) - 0.03125f;
                *((f32 *) (((u8 *) temp_a0) + 0xC)) = temp_f0;
                if (temp_f0 <= 0.0f) {
                    temp_v0_2 = *((void **) (((u8 *) temp_a0) + 0x20));
                    if (temp_v0_2 != 0) {
                        BattleFree(temp_v0_2);
                    }
                    BattleFree(*var_s0);
                    *var_s0 = 0;
                }
            }
        }
        var_s0 += 0x1;
    }
    while (var_s1 >= 0);
}

typedef struct {
    s32 kind;
    u8 pad4[8];
    f32 glow;
} Effect1324E8;

extern Effect1324E8 *D_0016F528[8];
extern void func_00132948();
extern void func_00132E38(Effect1324E8 *);

#define mSetMode(a) (*(void (**)(s32))0x100594)(a)
#define mSetColour(c) (*(void (**)(f32 *))0x100980)(c)

/* Draws the eight effects, brightening those whose glow is under 1. */
void func_001324E8(void) {
    f32 colour[4];
    s32 i;
    Effect1324E8 **effect;

    for (i = 7, effect = D_0016F528; i >= 0; i--, effect++) {
        if (*effect != NULL) {
            if ((*effect)->glow < 1.0f) {
                mSetMode(0x920);
                (*(void (**)(u32, s32))0x10097C)(0xFFFFFFFF, 0x800);
                colour[0] = (*effect)->glow - 1.0f;
                colour[1] = colour[2] = colour[3] = 0.0f;
                mSetColour(colour);
            } else {
                mSetMode(0x100);
            }
            if ((*effect)->kind < 3) {
                func_00132948(*effect);
            } else {
                func_00132E38(*effect);
            }
        }
    }
    colour[0] = colour[1] = colour[2] = colour[3] = 1.0f;
    mSetColour(colour);
    mSetMode(0x100);
}

typedef struct {
    f32 x, y, z;            /* +0x0 */
    f32 vx, vy, vz;         /* +0xC */
    s32 tilt;               /* +0x18 */
    s32 tiltSpeed;          /* +0x1C */
    s32 turn;               /* +0x20 */
    s32 turnSpeed;          /* +0x24 */
    s32 bounces;            /* +0x28 */
} Coin00132630;

typedef struct {
    s32 many;
    u8 pad4[0x1C];
    Coin00132630 *coins;    /* +0x20 */
} Task00132630;

extern s32 SePlay(s32, s32);

/* Tumbles the coins until they lie flat. */
void BtlDropCoinsUpdate(Task00132630 *task) {
    s32 count = 12;
    Coin00132630 *coin = task->coins;
    f32 f;

    if (task->many == 0) {
        count = 1;
    }
    for (; count > 0; count--, coin++) {
        if (coin->y == 0.9f && coin->vy == 0.0f) {
            coin->turnSpeed &= 0xFFFF;
            coin->tilt = (s32)((0x8000 - coin->tilt) * 0.9f + 32768.0f) & 0xFFFF;
            if (coin->turnSpeed <= 0x7FFF) {
                coin->turnSpeed = coin->turnSpeed * 0.9f;
            } else {
                coin->turnSpeed = 65536.0f - (0x10000 - coin->turnSpeed) * 0.9f;
            }
            coin->turn += coin->turnSpeed;
        } else {
            coin->vy -= 1.0f;
            coin->x += coin->vx;
            coin->y += coin->vy;
            coin->z += coin->vz;
            coin->tilt += coin->tiltSpeed;
            coin->turn += coin->turnSpeed;
            if (coin->y <= 0.9f) {
                if (coin->bounces == 0) {
                    SePlay(0x21, 0);
                    coin->bounces++;
                }
                coin->vx *= 0.5f;
                coin->vz *= 0.5f;
                coin->vy *= -0.5f;
                if (coin->vy <= 1.0f) {
                    coin->y = 0.9f;
                    coin->vy = 0.0f;
                    coin->tilt &= 0xFFFF;
                    if (coin->tilt < 0x4000) {
                        coin->tilt += 0x8000;
                    } else if (coin->tilt > 0xBFFF) {
                        coin->tilt -= 0x8000;
                    }
                } else {
                    coin->y = 1.8f - coin->y;
                    coin->tilt &= 0xFFFF;
                    if (coin->tilt < 0x4000) {
                        coin->tiltSpeed = coin->vy * -1024.0f;
                    } else if (coin->tilt > 0x7FFF) {
                        if (coin->tilt > 0xBFFF) {
                            coin->tiltSpeed = coin->vy * 1024.0f;
                        } else {
                            coin->tiltSpeed = coin->vy * -1024.0f;
                        }
                    } else {
                        coin->tiltSpeed = coin->vy * 1024.0f;
                    }
                    coin->turnSpeed &= 0xFFFF;
                    if (coin->turnSpeed <= 0x7FFF) {
                        coin->turnSpeed = coin->turnSpeed * 0.9f;
                    } else {
                        coin->turnSpeed = 65536.0f - (0x10000 - coin->turnSpeed) * 0.9f;
                    }
                }
            }
        }
    }
}

typedef struct {
    u8 pad0[0x3C];
    struct {
        f32 x, y, z;
    } direction;            /* +0x3C */
} Light00132948;

typedef struct {
    u8 pad0[8];
    f32 x, y, z;            /* +0x8 */
    s32 u, v;               /* +0x14 */
} Model00132948;

typedef struct {
    f32 x, y, z;
    u8 padC[0xC];
    s32 u;                  /* +0x18 */
    s32 pad1C;
    s32 v;                  /* +0x20 */
    u8 pad24[8];
} Piece00132948;

typedef struct {
    s32 kind;
    u8 pad4[0x1C];
    Piece00132948 *pieces;  /* +0x20 */
} Group00132948;

typedef struct {
    u8 pad0[0x40];
    u32 colour[3];
} View00132948;

extern Light00132948 D_00164B50;
extern View00132948 D_001655E8;
extern u8 D_00161AC8[];
extern f32 D_00164E58[];
extern Model00132948 *D_0016F548;
extern void *D_0016F54C;
extern Model00132948 *D_0016F550;
extern void *D_0016F554;
extern void DrawViewSet(s32);

typedef struct {
    f32 x, y, z;
} Vec00132948;

/* Draws a group of flying pieces, the glow first and then the lit shape. */
void func_00132948(Group00132948 *group) {
    Vec00132948 direction;
    Light00132948 *light;
    Model00132948 *model;
    Piece00132948 *piece;
    s32 count;
    s32 i;

    (*(s32 (**)(f32, f32, f32))0x10334C)(0.2f, 0.2f, 0.2f);
    (*(void (**)(s32))0x103364)(1);
    light = &D_00164B50;
    direction = *(Vec00132948 *)&light->direction;
    ((void (*)(Vec00132948 *)) *(s32 *)0x100AA4)(&direction);
    (*(s32 (**)(f32, f32, f32))0x103390)(direction.x, direction.y, direction.z);
    (*(void (**)(s32, f32, f32, f32))0x10336C)(1, 1.0f, 1.0f, 1.0f);
    (*(void (**)(s32, s32))0x10337C)(1, 1);
    (*(void (**)(s32, f32))0x103380)(1, 0.5f);
    (*(void (**)(s32, f32))0x103368)(1, 0.0f);
    (*(void (**)(s32))0x103350)(0);
    (*(void (**)(s32))0x103394)(0);
    (*(void (**)(void))0x103370)();
    piece = group->pieces;
    if (group->kind == 1) {
        model = D_0016F550;
        (*(s32 (**)(void *))0x100A14)(D_0016F554);
    } else {
        model = D_0016F548;
        (*(s32 (**)(void *))0x100A14)(D_0016F54C);
    }
    count = group->kind == 0 ? 1 : 12;
    for (; count > 0; count--) {
        model->x = piece->x;
        model->u = piece->u;
        model->y = piece->y;
        model->v = piece->v;
        model->z = piece->z;
        piece++;
        ((void (*)(Model00132948 *)) *(s32 *)0x103304)(model);
    }
    (*(void (**)(void *))0x100A14)(D_00161AC8);
    (*(s32 (**)(void))0x10087C)();
    (*(void (**)(s32, f32 *))0x1007E8)(0, D_00164E58);
    (*(void (**)(f32, f32, f32))0x1004DC)((f32)(D_001655E8.colour[0] >> 16) * 0.00390625f,
                                          (f32)(D_001655E8.colour[1] >> 8) * 0.00390625f,
                                          (f32)D_001655E8.colour[2] * 0.00390625f);
    (*(void (**)(f32, f32))0x1004E0)(0.0f, 1.0f);
    (*(void (**)(f32, f32, f32))0x1004D8)(0.0f, 0.5f, 0.5f);
    piece = group->pieces;
    if (group->kind == 1) {
        model = D_0016F550;
    } else {
        model = D_0016F548;
    }
    count = group->kind == 0 ? 1 : 12;
    for (; count > 0; count--) {
        model->x = piece->x;
        model->u = piece->u;
        model->y = piece->y;
        model->v = piece->v;
        model->z = piece->z;
        piece++;
        ((void (*)(Model00132948 *)) *(s32 *)0x100478)(model);
    }
    (*(void (**)(void))0x10080C)();
    DrawViewSet(0);
}
