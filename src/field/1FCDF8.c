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
extern Camera D_00239DB8;
extern f32 D_00239E2C;
extern f32 CamFovDistance(s32);

/* Puts the camera at one of its three distances. */
void func_001FCDF8(s32 zoom) {
    D_00247288 = zoom;
    switch (zoom) {
    case 0:
        D_00239DB8.distance = 2400.0f;
        D_00239DB8.angle = 0x1555;
        (*(void (**)(void *, s32)) 0x100960)(D_00239DB8.view, 0xE38);
        break;
    case 1:
        D_00239DB8.distance = 1400.0f;
        D_00239DB8.angle = 0xE38;
        (*(void (**)(void *, s32)) 0x100960)(D_00239DB8.view, 0x1555);
        break;
    case 2:
        D_00239DB8.distance = 4500.0f;
        D_00239DB8.angle = 0x16C1;
        (*(void (**)(void *, s32)) 0x100960)(D_00239DB8.view, 0x888);
        break;
    }
    D_00239E2C = CamFovDistance(D_00239DB8.unk20);
}
