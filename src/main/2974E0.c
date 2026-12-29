/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 _sceMcCmdNo;
extern s32 _sceMcClient;
extern s32 _sceMcRecvBuf;

s32 *_sceMcGetRpcClient(s32 **arg0, s32 **arg1) {
    *arg0 = &_sceMcRecvBuf;
    *arg1 = &_sceMcCmdNo;
    return &_sceMcClient;
}
