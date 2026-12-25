#include "common.h"
#include "field_msg.h"

extern u8 D_00236E8E;  /* fast-forwarding */
extern u16 D_00236E98; /* frames per line */
extern u16 D_00237292;
void func_00193978(void);

extern u8 D_00236E09; /* kind of the open box */
extern u8 D_00236E8E; /* fast-forwarding */
void MsgArrowShow(u16 kind, u16 where);

/* Page code 0x1F. */
void MsgNewLine(void) {
    gWin.x = 0;
    gWin.line += 2;
    if (D_00237292 & 1) {
        func_00193978();
    }
    if (D_00236E8E == 0 && !(gWin.flags & (WIN_CHOICE | WIN_EVENT | 0x1000))) {
        gWin.flags |= WIN_TIMER | WIN_PAUSE;
        gWin.timer = D_00236E98;
    }
}

/* Page code 0x1A: the page is complete. */
void MsgPageBreak(void) {
    gWin.x = 0;
    gWin.flags |= WIN_PAGE_DONE | WIN_PAUSE;
    gWin.line += 2;
    if (D_00237292 & 1) {
        func_00193978();
    }
    gWin.line = 0;
    if (!(gWin.flags & 0x2000)) {
        if (D_00236E09 == 2) {
            MsgArrowShow(1, 0);
        } else {
            MsgArrowShow(1, 1);
        }
    }
    D_00236E8E = 0;
}
