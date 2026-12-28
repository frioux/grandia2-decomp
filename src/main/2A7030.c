/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

struct sceSifCmdHdr;
u32 _sceSifSendCmd(s32, s32, struct sceSifCmdHdr *, s32, void *, u32, s32);
s32 isceSifSendCmd(s32, s32, s32, s32, s32, s32);
s32 isceSifSendCmd(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    return _sceSifSendCmd(arg0, 1, arg1, arg2, arg3, arg4, arg5);
}
