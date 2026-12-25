#include "common.h"
#include "field_msg.h"

extern u16 D_00236EAA; /* arrow to show when the timer ends */
extern u16 D_00236EAC;

void MsgCursorSet(u8 kind, u16 x, u16 y);

/* Shows the arrow that asks for a button, below or above the text. */
void MsgArrowShow(u16 kind, u16 where) {
    if (!(gWin.flags & WIN_NO_ARROW)) {
        if (gWin.timer != 0) {
            D_00236EAA = kind;
            D_00236EAC = where;
        } else if (where == 0) {
            MsgCursorSet(kind, 0x230, 0x88);
            NO_TAIL_CALL();
        } else if (where == 1) {
            MsgCursorSet(kind, 0x230, 0x1A8);
            NO_TAIL_CALL();
        }
    }
}
