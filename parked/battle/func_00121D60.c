/* Parked: score 1040. Saved registers and the order of the loop blocks differ. */
#include "common.h"

typedef struct  {
    f32 level;
    f32 pad4;
    f32 ambientScale;
    f32 padC;
    f32 sunScale;
    f32 sun[3];
    u8 pad20[0x1C];
    f32 aim[3];
} Light00121D60;
typedef struct  {
    u32 flags;
    f32 level;
    f32 place[3];
    f32 fade;
    f32 colour[3];
    f32 aim[2];
} Lamp00121D60;
typedef struct  {
    s32 index[3];
    f32 fade;
    f32 ambient[3];
} Nearest00121D60;
extern Light00121D60 D_00164B50;
extern Lamp00121D60 D_00164B98[];
extern Nearest00121D60 D_16D730;
extern f32 D_0016D724;

void func_00121D60(s32 mode, f32 amount) {
    Light00121D60 *light;
    Lamp00121D60 *lamp;
    f32 r;
    f32 g;
    f32 b;
    s32 i;
    s32 k;
    s32 slot;
    if (D_16D730.index[2] != 16) {
        (*((void (**)(s32)) 0x1004E8))(4);
    } else
        if (D_16D730.index[1] != D_16D730.index[2]) {
        (*((void (**)(s32)) 0x1004E8))(3);
    } else
        if (D_16D730.index[0] != D_16D730.index[1]) {
        (*((void (**)(s32)) 0x1004E8))(2);
    } else {
        (*((void (**)(s32)) 0x1004E8))(1);
    }
    light = &D_00164B50;
    if ((light->level > 0.0f) && (light->sunScale > 0.0f)) {
        if (mode == 1) {
            (*((void (**)(s32, f32, f32, f32)) 0x1004EC))(1, ((light->sun[0] * light->sunScale) * light->level) * (1.0f - D_16D730.fade), ((light->sun[1] * light->sunScale) * light->level) * (1.0f - D_16D730.fade), ((light->sun[2] * light->sunScale) * light->level) * (1.0f - D_16D730.fade));
        } else {
            (*((void (**)(s32, f32, f32, f32)) 0x1004EC))(1, (((light->sun[0] * light->sunScale) * light->level) * (1.0f - D_16D730.fade)) * D_0016D724, (((light->sun[1] * light->sunScale) * light->level) * (1.0f - D_16D730.fade)) * D_0016D724, (((light->sun[2] * light->sunScale) * light->level) * (1.0f - D_16D730.fade)) * D_0016D724);
        }
        (*((void (**)(f32, f32, f32)) 0x100500))(light->aim[0], light->aim[1], light->aim[2]);
        (*((void (**)(s32, s32)) 0x1004FC))(1, 1);
    } else {
        (*((void (**)(s32, s32)) 0x1004FC))(1, 0);
    }
    r = ((light->sun[0] * light->ambientScale) * (1.0f - (&D_16D730)->fade)) + ((&D_16D730)->ambient[0] * (&D_16D730)->fade);
    g = ((light->sun[1] * light->ambientScale) * (1.0f - (&D_16D730)->fade)) + ((&D_16D730)->ambient[1] * (&D_16D730)->fade);
    b = ((light->sun[2] * light->ambientScale) * (1.0f - (&D_16D730)->fade)) + ((&D_16D730)->ambient[2] * (&D_16D730)->fade);
    (*((void (**)(f32, f32, f32)) 0x1004E4))(((2.0f - r) * amount) + r, ((2.0f - g) * amount) + g, ((2.0f - b) * amount) + b);
    for (i = 0; i < 3; i++) {
        if (i == 0) {
            k = (&D_16D730)->index[0];
            if (k == 16) {
                break;
            }
            slot = 2;
        } else
            if (i == 1) {
            k = (&D_16D730)->index[1];
            if (k == 16) {
                break;
            }
            slot = 3;
        } else {
            k = (&D_16D730)->index[2];
            do {
                if (k == 16) {
                    break;
                }
            }
            while (0);
            slot = 4;
        }
        do {
            lamp = &D_00164B98[k];
        }
        while (0);
        (*((void (**)(s32, f32, f32, f32)) 0x1004EC))(slot, ((lamp->colour[0] * lamp->fade) * lamp->level) * (1.0f - (&D_16D730)->fade), ((lamp->colour[1] * lamp->fade) * lamp->level) * (1.0f - (&D_16D730)->fade), ((lamp->colour[2] * lamp->fade) * lamp->level) * (1.0f - (&D_16D730)->fade));
        (*((void (**)(s32, f32, f32, f32)) 0x1004F4))(slot, lamp->place[0], lamp->place[1], lamp->place[2]);
        (*((void (**)(s32, f32, f32)) 0x1004F8))(slot, lamp->aim[0], lamp->aim[1]);
        (*((void (**)(s32, s32)) 0x1004FC))(slot, 1);
    }
    (*((void (**)(void)) 0x1004F0))();
}
