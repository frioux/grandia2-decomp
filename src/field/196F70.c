#include "common.h"
#include "field_msg.h"

extern u8 D_00236DFB;    /* window state the script waits on */
extern u8 D_00236E8F;    /* waiting for a sound to load */
extern u16 D_00236E90;   /* handle waited on */
extern u8 D_00236E94;    /* lay out more text once it has loaded */
extern f32 D_00236EA0;   /* script wait, in frames */
extern u8 *D_0023A358;   /* the game's save data */

void MsgStepScript(s32 fromRequest);

/* The script's frame: waits for timers, sounds and the window, then runs. */
void MsgScriptTick(void) {
    SdStatus status;

    if (func_00192360(0x8CA)) {
        if (D_00236EA0 > 0) {
            D_00236EA0 -= 1.2f;
            return;
        }
        D_00236EA0 = 0;
    } else if (D_00236EA0 != 0) {
        D_00236EA0 -= 1.0f;
        return;
    }
    if (D_00236E8F) {
        sdGetStatus(gChannels[D_00236E90].handle, &status);
        if (status.state == SD_LOADING) {
            return;
        }
        if (status.state == SD_READY) {
            if (D_00236E94) {
                gWin.flags = (gWin.flags & ~WIN_TIMER) | WIN_LAYOUT;
            }
            D_00236E8F = 0;
        }
    }
    if (gMsg.id != MSG_NONE) {
        if (gMsg.savedWait != 0xFF) {
            u8 state = D_00236DFB = gWin.state;

            if (state != WIN_CLOSED) {
                return;
            }
            gMsg.savedWait = state;
            MsgBoxesClose();
            MsgPortraitsInit();
        }
        if (gMsg.flags & MSG_RUN_ON_REQUEST) {
            MsgStepScript(0);
        } else {
            MsgStepScript(1);
        }
    } else {
        D_0023A358[0x22] &= 0x7F;
    }
}
