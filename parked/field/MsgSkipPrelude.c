/* PARKED: about 62%, same size. The disc duplicates the loop's entry test and tests the code again as a second u8 value; gcc either merges the entry test or hoists the constants. */
#include "common.h"
#include "field_msg.h"

u8 *MsgCommandJump(u8 *script);
u8 *MsgVarCommand(u8 *script, s32 size);
u8 *ScriptFlagOp(u8 *script);

u8 *MsgSkipPrelude(u8 *script) {
    u8 code;
    u8 op;

    code = *script;
    if ((u32)(code - 8) < 4 || code == 3) {
    next:
            op = code;
        if (op == 3) {
                script = MsgCommandJump(script + 1);
            } else if (op == 8) {
                script = MsgVarCommand(script + 1, 0);
            } else if (op == 9) {
                script = MsgVarCommand(script + 1, 1);
            } else if (op == 0xA) {
                script = MsgVarCommand(script + 1, 2);
            } else if (op == 0xB) {
                script = ScriptFlagOp(script + 1);
            }
            code = *script;
        if ((u32)(code - 8) < 4 || code == 3) {
            goto next;
        }
    }
    return script;
}
