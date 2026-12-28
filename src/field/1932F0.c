#include "common.h"

u8 *MsgSkipPrelude(u8 *);
u8 *ScriptFlagOp(u8 *);
u8 *MsgCommandJump(u8 *);
u8 *MsgVarCommand(u8 *, s8);
u8 *MsgSkipPrelude(u8 *p) {
    while ((*p >= 8 && *p <= 11) || *p == 3) {
        if (*p == 3) {
            p = MsgCommandJump(p + 1);
        } else if (*p == 8) {
            p = MsgVarCommand(p + 1, 0);
        } else if (*p == 9) {
            p = MsgVarCommand(p + 1, 1);
        } else if (*p == 10) {
            p = MsgVarCommand(p + 1, 2);
        } else if (*p == 11) {
            p = ScriptFlagOp(p + 1);
        }
    }
    return p;
}
