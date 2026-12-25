#include "common.h"
#include "field_msg.h"

extern u8 *D_00236E24; /* command or character being read */
void MsgLayout(void);

/* Lays the choice lines out again, to move the highlight. */
void MsgChoiceRedraw(void) {
    u8 flags = gWin.flags;

    gWin.x = 0;
    gWin.line = 0;
    gWin.flags = (gWin.flags & ~WIN_CLOSING) | 0x4000;
    D_00236E24 = gWin.choiceText;
    MsgLayout();
    gWin.flags = flags;
}
