#include "common.h"

extern u8 *D_0024730C;
extern char D_002472D0[];
extern s32 func_002362E0(f32);

char *func_001FEFD0(void) {
    if (D_0024730C == 0) {
        return 0;
    }
    (*(void (**)(char *, char *, s32))0x101998)(D_002472D0, STR_002446D0,
                                                func_002362E0(*(s32 *)(D_0024730C + 4) * 0.001f));
    return D_002472D0;
}
