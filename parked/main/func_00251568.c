/* score 290, 8 rows differ: 144 bytes against the disc's 140. */
#include "common.h"

extern s32 D_002AF394;
extern u8 D_002E4EE0[];
extern s32 func_0025ED68(s32);
extern s32 func_00251608(s32);

s32 func_00251568(void) {
    s32 i;
    s32 n;

    if (D_002AF394 == 0) {
        n = 0;
        for (i = 0; i < 8; i++) {
            if (func_0025ED68(D_002E4EE0[i]) == 1) {
                n++;
            }
        }
        if (n == 0) {
            return func_00251608(0);
        }
    }
    return 0;
}
