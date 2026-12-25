#include "common.h"
#include "field_msg.h"

extern u8 D_00236E09;  /* kind of the open box */
extern u8 *D_00236E24; /* command or character being read */
void func_001956E8(s32 arg0);
void MsgBoxesClose(void);
void MsgPortraitsInit(void);
void func_00192B20(void);
void func_00191DC8(void);

void func_00191DC8(void) {
}

/* Ends the message: the script is over and the window and boxes close. */
void MsgClose(void) {
    D_00236E24 = (u8 *)-1;
    gWin.state = WIN_CLOSED;
    gMsg.flags |= MSG_SCRIPT_DONE;
    D_00236E09 = 0xFF;
    func_001956E8(0);
    if ((gBoxes[0].flags & BOX_CLOSING) || (gBoxes[1].flags & BOX_CLOSING)) {
        MsgBoxesClose();
        MsgPortraitsInit();
        func_00192B20();
    }
    func_00191DC8();
}
