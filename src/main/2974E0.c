/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 _sceMcCmdNo;
extern s32 D_1147B40;
extern s32 D_1149100;

s32 *func_002974E0(s32 **arg0, s32 **arg1) {
    *arg0 = &D_1149100;
    *arg1 = &_sceMcCmdNo;
    return &D_1147B40;
}
