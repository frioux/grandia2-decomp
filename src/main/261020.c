#include "common.h"

extern s32 D_00820BB0[];
extern void func_0027C5A0(s32);
extern s32 func_0027CCD0(s32);
extern s32 D_820BB0;
extern s32 func_0027CCF0(s32);

void func_00261020(s32 channel) {
    func_0027C5A0(D_00820BB0[channel]);
}

s32 func_00261038(s32 arg0) {
    return func_0027CCD0(*((s32 *) ((arg0 * 4) + ((u8 *) (&D_820BB0)))));
}

s32 func_00261068(s32 arg0) {
    return func_0027CCF0(*((s32 *) ((arg0 * 4) + ((u8 *) (&D_820BB0)))));
}
