/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 D_003FA750;

s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern u8 D_114C700[];
extern s32 D_114C740;
extern s32 D_114C7C0;

s32 func_002A8F78(s32 value) {
    if (D_003FA750 < 0) {
        return 0;
    }
    D_114C7C0 = value;
    if (sceSifCallRpc(D_114C700, 2, 0, &D_114C7C0, 4, &D_114C740, 4, NULL, NULL) < 0) {
        return -1;
    }
    return D_114C740;
}
