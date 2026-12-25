#include "common.h"
#include "field_msg.h"

extern u8 D_00236E09; /* kind of the open box */
extern u8 D_00236E0A; /* box kind the request asked for */
void MsgCursorSet(u8 kind, u16 x, u16 y);

/* Sets up box kind 0x80. */
void MsgSystemBox(void) {
    if (D_00236E09 != 2) {
        gWin.flags |= 0x2000;
        if (gMsg.id == 0xEF00) {
            D_00236E0A = 6;
        } else {
            D_00236E0A = 5;
        }
        MsgCursorSet(0, 0, 0);
    }
}
