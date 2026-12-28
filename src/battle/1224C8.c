#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec3;


typedef struct {
    u32 flags;
    f32 level;              /* +0x4 */
    f32 place[3];           /* +0x8 */
    f32 fade;               /* +0x14 */
    f32 colour[3];          /* +0x18 */
    f32 aim[2];             /* +0x24 */
} Lamp00122550;

typedef struct {
    u8 pad0[0xC];
    f32 fade;               /* +0xC */
    u8 pad10[0x10];
    f32 unk20;              /* +0x20 */
    f32 ambient[3];         /* +0x24 */
    u8 pad30[0xC];
    Vec3 unk3C;
    Lamp00122550 lamp[16];  /* +0x48 */
} Light00122550;

extern Light00122550 D_00164B50;

void func_001224C8(void) {
    Light00122550 *c = &D_00164B50;
    Vec3 v;

    (*(void (**)(f32, f32, f32))0x1004DC)(1.0f, 1.0f, 1.0f);
    (*(void (**)(f32, f32))0x1004E0)(0.0f, c->fade);
    (*(s32 (**)(s32, Vec3 *, Vec3 *))0x100428)(0, &c->unk3C, &v);
    (*(void (**)(f32, f32, f32))0x1004D8)(v.x, v.y, v.z);
}

typedef struct {
    s32 index[3];
} Nearest00122550;

extern Nearest00122550 D_0016D730;

/* Hands the ambient light and up to three lamps to the renderer. */
void func_00122550(void) {
    Light00122550 *light;
    Lamp00122550 *lamps;
    Lamp00122550 *lamp;
    s32 slot;
    s32 i;
    s32 n;
    f32 r;
    f32 g;
    f32 b;

    if (D_0016D730.index[2] != 16) {
        (*(void (**)(s32))0x1004E8)(4);
    } else if (D_0016D730.index[1] != D_0016D730.index[2]) {
        (*(void (**)(s32))0x1004E8)(3);
    } else if (D_0016D730.index[0] != D_0016D730.index[1]) {
        (*(void (**)(s32))0x1004E8)(2);
    } else {
        (*(void (**)(s32))0x1004E8)(1);
    }
    light = &D_00164B50;
    lamps = light->lamp;
    (*(void (**)(s32, s32))0x1004FC)(1, 0);
    r = light->ambient[0];
    g = light->ambient[1];
    b = light->ambient[2];
    (*(void (**)(f32, f32, f32))0x1004E4)(r * light->fade, g * light->fade, b * light->fade);
    for (i = 0; i < 3; i++) {
        if (i == 0) {
            if (D_0016D730.index[0] == 16) {
                break;
            }
            slot = 2;
            lamp = &lamps[D_0016D730.index[0]];
        } else if (i == 1) {
            if (D_0016D730.index[1] == 16) {
                break;
            }
            slot = 3;
            lamp = &lamps[D_0016D730.index[1]];
        } else {
            if (D_0016D730.index[2] == 16) {
                break;
            }
            slot = 4;
            lamp = &lamps[D_0016D730.index[2]];
        }
        (*(void (**)(s32, f32, f32, f32))0x1004EC)(slot, lamp->colour[0] * lamp->fade * lamp->level,
                                                   lamp->colour[1] * lamp->fade * lamp->level,
                                                   lamp->colour[2] * lamp->fade * lamp->level);
        (*(void (**)(s32, f32, f32, f32))0x1004F4)(slot, lamp->place[0], lamp->place[1], lamp->place[2]);
        (*(void (**)(s32, f32, f32))0x1004F8)(slot, lamp->aim[0], lamp->aim[1]);
        (*(void (**)(s32, s32))0x1004FC)(slot, 1);
    }
    (*(void (**)(void))0x1004F0)();
}

/* The same as func_00122550 for the other renderer, at half the lamps. */
void func_00122778(void) {
    Light00122550 *light;
    Lamp00122550 *lamps;
    Lamp00122550 *lamp;
    s32 slot;
    s32 i;
    s32 n;
    f32 r;
    f32 g;
    f32 b;

    (*(void (**)(void))0x103308)();
    if (D_0016D730.index[2] != 16) {
        (*(void (**)(s32))0x103364)(4);
    } else if (D_0016D730.index[1] != D_0016D730.index[2]) {
        (*(void (**)(s32))0x103364)(3);
    } else if (D_0016D730.index[0] != D_0016D730.index[1]) {
        (*(void (**)(s32))0x103364)(2);
    } else {
        (*(void (**)(s32))0x103364)(1);
    }
    light = &D_00164B50;
    lamps = light->lamp;
    (*(void (**)(s32, s32))0x10338C)(1, 0);
    r = light->ambient[0];
    g = light->ambient[1];
    b = light->ambient[2];
    (*(void (**)(f32, f32, f32))0x10334C)(r * light->unk20 * light->fade, g * light->unk20 * light->fade, b * light->unk20 * light->fade);
    for (i = 0; i < 3; i++) {
        if (i == 0) {
            if (D_0016D730.index[0] == 16) {
                break;
            }
            slot = 2;
            lamp = &lamps[D_0016D730.index[0]];
        } else if (i == 1) {
            if (D_0016D730.index[1] == 16) {
                break;
            }
            slot = 3;
            lamp = &lamps[D_0016D730.index[1]];
        } else {
            if (D_0016D730.index[2] == 16) {
                break;
            }
            slot = 4;
            lamp = &lamps[D_0016D730.index[2]];
        }
        (*(void (**)(s32, f32, f32, f32))0x10336C)(slot, lamp->colour[0] * lamp->fade * lamp->level * 0.5f,
                                                   lamp->colour[1] * lamp->fade * lamp->level * 0.5f,
                                                   lamp->colour[2] * lamp->fade * lamp->level * 0.5f);
        (*(void (**)(s32, f32, f32, f32))0x103374)(slot, lamp->place[0], lamp->place[1], lamp->place[2]);
        (*(void (**)(s32, f32, f32))0x103378)(slot, lamp->aim[0], lamp->aim[1]);
        (*(void (**)(s32, s32))0x10337C)(slot, 0);
        (*(void (**)(s32, s32))0x10338C)(slot, 1);
    }
    (*(void (**)(s32))0x103350)(0);
    (*(void (**)(s32))0x103394)(0);
    (*(void (**)(void))0x103370)();
}
