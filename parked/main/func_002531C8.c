/* 295: the disc keeps result in a1, ours in a0, which changes the last three tests. */
#include "common.h"

extern char D_40A240[];
extern s32 func_00297D80(s32, s32, s32, s32, s32, char *);
extern s32 func_00297B08(s32, s32 *, s32 *);

s32 func_002531C8(s32 a, s32 b) {
    s32 r;
    s32 cmd, result;

    r = func_00297D80(a, 0, b, 0, 1, D_40A240);
    if (r < 0) {
        return -0xFB;
    }
    if (r != 0) {
        return -1;
    }
    func_00297B08(0, &cmd, &result);
    if (result == 0) {
        return -0xFB;
    }
    if (result == 1) {
        return 0;
    }
    if (result == -2) {
        return -0xFD;
    }
    return result > -0xB ? -0xFB : -0xFF;
}
