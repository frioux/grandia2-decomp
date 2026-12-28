/* score 60: order of the button words written for each report. */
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
extern Mouse dbgPointer;
extern s32 func_0025F658(Report *);

void func_00291418(void) {
    s32 pressed = 0;
    s32 buttons;
    while (func_0025F658(&D_00401AC0), D_00401AC0.ready != 0) {
        buttons = D_00401AC0.buttons;
        {
            s32 down = buttons & (buttons ^ D_00401934);
            pressed |= down;
            D_00401938 = down;
            D_00401934 = buttons;
            D_00401930 = buttons;
        }
        if (!((dbgPointer.x == D_00401AC0.dx) && (dbgPointer.y == D_00401AC0.dy))) {
            dbgPointer.x += D_00401AC0.dx;
            dbgPointer.moved = 1;
            dbgPointer.y += D_00401AC0.dy;
            if (dbgPointer.x < 0) {
                dbgPointer.x = 0;
            } else
                if (dbgPointer.x > D_00401A8C) {
                dbgPointer.x = D_00401A8C;
            }
            if (dbgPointer.y < 0) {
                dbgPointer.y = 0;
            } else
                if (dbgPointer.y > D_00401A90) {
                dbgPointer.y = D_00401A90;
            }
        } else {
            dbgPointer.moved = 0;
        }
    }
    dbgPointer.pressed = (D_00401930 & (D_00401930 ^ dbgPointer.previous)) | pressed;
    dbgPointer.buttons = D_00401930;
    dbgPointer.previous = D_00401930;
}
