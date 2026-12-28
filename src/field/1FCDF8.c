#include "common.h"

typedef struct {
    u8 pad0[4];
    u8 view[0x1C];
    s32 unk20;
    u8 pad24[0x2C];
    f32 distance;
    s32 angle;
} Camera;

extern s16 D_00247288;
extern Camera camField;
extern f32 D_00239E2C;
extern f32 func_00212F00(s32);

/* Puts the camera at one of its three distances. */
void func_001FCDF8(s32 zoom) {
    D_00247288 = zoom;
    switch (zoom) {
    case 0:
        camField.distance = 2400.0f;
        camField.angle = 0x1555;
        (*(void (**)(void *, s32)) 0x100960)(camField.view, 0xE38);
        break;
    case 1:
        camField.distance = 1400.0f;
        camField.angle = 0xE38;
        (*(void (**)(void *, s32)) 0x100960)(camField.view, 0x1555);
        break;
    case 2:
        camField.distance = 4500.0f;
        camField.angle = 0x16C1;
        (*(void (**)(void *, s32)) 0x100960)(camField.view, 0x888);
        break;
    }
    D_00239E2C = func_00212F00(camField.unk20);
}
