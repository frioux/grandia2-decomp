/* score 10 - near miss, registers or instruction order differ */
#include "common.h"

extern s8 D_002397FE;
extern f32 D_0023AEFC;
extern s32 D_0023AED4;
extern s32 D_0024931C;
extern s32 D_00249320;

typedef struct  {
    u8 pad0[0x54];
    s32 pitch;
} S213290;

volatile long long func_00213290(s32 arg0, S213290 *arg1) {
    int new_var;
    f32 rate = D_0023AEFC;
    if (D_002397FE == 1) {
        s32 max = D_00249320;
        s32 min = D_0024931C;
        s32 mode = D_0023AED4;
        s32 step = (max - min) / rate;
        s32 v = arg1->pitch;
        if (mode == 1) {
            v += ((max - v) > 0) * step;
            new_var = max < v;
            if (new_var) {
                v = max;
            }
        } else {
            new_var = v - min;
            if (new_var > 0) {
                v -= step;
            }
            if (v < min) {
                v = min;
            }
        }
        arg1->pitch = v;
    }
}
