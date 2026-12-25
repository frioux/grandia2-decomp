/* levers best, score 10. */
#include "common.h"

extern char D_40A240[];
extern s32 func_00297D80(s32, s32, s32, s32, s32, char *);
extern s32 func_00297B08(s32, s32 *, s32 *);

s32 func_002531C8(s32 a, s32 b) {
    s32 r;
    s32 cmd;
    s32 result;
    short new_var;
    r = func_00297D80(a, 0, b, 0, 1, D_40A240);
    do {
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
        if (result == (-2)) {
            return -0xFD;
        }
    }
    while (0);
    new_var = -0xB;
    return (result <= new_var) ? (-0xFF) : (-0xFB);
}
