#include "common.h"

extern s32 D_002E6524, D_002E6520, D_002E66D8;
extern u8 D_002E653C[];
extern s32 D_002E6678[];
extern s32 func_00297C48(s32, s32, u8 *, u8 *, u8 *);
extern s32 func_00297B08(s32, s32 *, s32 *);

s32 func_002540B0(s32 port) {
    s32 r;
    s32 cmd, result;

    switch (D_002E6524) {
    case 0:
        D_002E6678[0x18] = 0;
        r = func_00297C48(port, 0, D_002E653C + port * 0x20, D_002E653C + port * 0x20 + 4, D_002E653C + port * 0x20 + 8);
        if (r == 0) {
            D_002E6524++;
        }
        if (r < 0) {
            D_002E6678[0x18] = -0xFB;
            return -0xFB;
        }
        if (r > 0) {
            D_002E6678[0x18] = -1;
            return -1;
        }
    case 1:
        r = func_00297B08(1, &cmd, &result);
        if (r != 0) {
            if (r != 1) {
                return 0;
            }
            D_002E6524 = 0;
            D_002E6520++;
            if (result == -2) {
                D_002E66D8 = -0xFD;
                return -0xFD;
            }
        }
    default:
        return 0;
    }
}
