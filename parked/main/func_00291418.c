/* score 165: order of the button words written for each report. */
#include "common.h"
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
extern volatile s32 D_00401934;
extern volatile s32 D_00401938;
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
            D_00401934 = buttons;
            pressed |= down;
            D_00401930 = buttons;
            D_00401938 = down;
        }
        if (!((D_003F9F20.x == D_00401AC0.dx) && (D_003F9F20.y == D_00401AC0.dy))) {
            D_003F9F20.x += D_00401AC0.dx;
            D_003F9F20.y += D_00401AC0.dy;
            D_003F9F20.moved = 1;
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
