#include "common.h"
#include "field_msg.h"

extern u8 D_00236DF9; /* text color */

/* Highlights the line being laid out if it is the selected choice. */
void MsgChoiceColor(void) {
    if (gWin.line >> 1 == gWin.choice) {
        D_00236DF9 = 0xEF;
    } else {
        D_00236DF9 = 0xF;
    }
}
