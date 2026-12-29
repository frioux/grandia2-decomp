#include "common.h"
/* G: 8 */

typedef struct {
    u8 b[0x60];
} Image;
extern void sceGsSetDefLoadImage(Image *, s16, s32, s32, s32, s32, s32, s32);
extern void FlushCache(s32);
extern void sceGsExecLoadImage(Image *, u8 *);
extern void sceGsSyncPath(s32, s32);
extern Image D_01141FD0;
extern Image D_01142030;
extern u8 D_003F9E80[];
extern u8 D_003F9F00[];
extern s32 D_00401A84;
extern s32 D_00401A88;

void func_00291330(void) {
    sceGsSetDefLoadImage(&D_01141FD0, D_00401A84, 1, 0x14, 0, 0, 0x10, 0xC);
    FlushCache(0);
    sceGsExecLoadImage(&D_01141FD0, D_003F9E80);
    sceGsSyncPath(0, 0);
    sceGsSetDefLoadImage(&D_01142030, D_00401A88, 1, 2, 0, 0, 8, 2);
    FlushCache(0);
    sceGsExecLoadImage(&D_01142030, D_003F9F00);
    sceGsSyncPath(0, 0);
}

extern s32 D_00401A80;
extern s32 func_00291150(s32, s32, s32);

void func_002913E8(s32 a, s32 b) {
    D_00401A80 = func_00291150(D_00401A80, a, b);
}

/* G: 8 */

typedef struct  {
    u8 unk0;
    u8 ready;
    u8 buttons;
    s8 dx;
    s8 dy;
} Report;
typedef struct  {
    s16 x;
    s16 y;
    u16 buttons;
    u16 unk6;
    u16 pressed;
    u16 previous;
    u16 moved;
} Mouse;
extern Report D_00401AC0;
extern s32 D_00401930;
extern s32 D_00401934;
extern s32 D_00401938;
extern s32 D_00401A8C;
extern s32 D_00401A90;
extern Mouse D_003F9F20;
extern s32 func_0025F658(Report *);

void func_00291418(void) {
    s32 pressed = 0;
    s32 buttons;
    while (func_0025F658(&D_00401AC0), D_00401AC0.ready != 0) {
        buttons = D_00401AC0.buttons;
        {
            s32 down = buttons & (buttons ^ D_00401934);
            D_00401930 = buttons;
            D_00401938 = down;
            D_00401934 = buttons;
            pressed |= down;
        }
        if (!((D_003F9F20.x == D_00401AC0.dx) && (D_003F9F20.y == D_00401AC0.dy))) {
            D_003F9F20.x += D_00401AC0.dx;
            D_003F9F20.moved = 1;
            D_003F9F20.y += D_00401AC0.dy;
            if (D_003F9F20.x < 0) {
                D_003F9F20.x = 0;
            } else
                if (D_003F9F20.x > D_00401A8C) {
                D_003F9F20.x = D_00401A8C;
            }
            if (D_003F9F20.y < 0) {
                D_003F9F20.y = 0;
            } else
                if (D_003F9F20.y > D_00401A90) {
                D_003F9F20.y = D_00401A90;
            }
        } else {
            D_003F9F20.moved = 0;
        }
    }
    D_003F9F20.pressed = (D_00401930 & (D_00401930 ^ D_003F9F20.previous)) | pressed;
    D_003F9F20.buttons = D_00401930;
    D_003F9F20.previous = D_00401930;
}
