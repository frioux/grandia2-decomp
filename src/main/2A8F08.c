/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 _sceSifIopHeapBindState;

s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern u8 D_114C700[];
extern s32 D_114C740;
extern s32 D_114C780;

s32 func_002A8F08(s32 value) {
    if (_sceSifIopHeapBindState >= 0) {
        D_114C780 = value;
        if (sceSifCallRpc(D_114C700, 1, 0, &D_114C780, 4, &D_114C740, 4, NULL, NULL) >= 0) {
            return D_114C740;
        }
    }
    return 0;
}
