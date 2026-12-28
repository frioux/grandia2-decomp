#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 toX;
    f32 toY;
} Scroll1C60A0;

extern s32 D_00246C30;
extern Scroll1C60A0 D_00246C38;
extern void func_00222518(f32 *a, f32 *b);
extern s32 func_001C6968(void);
extern void func_001C6300(void);


/* slide the view toward its target and draw it */
void func_001C60A0(void) {
    s32 draw = 1;
    f32 step[4];
    f32 delta[4];
    f32 pad[4];

    if (D_00246C30 != 0) {
        if (D_00246C38.x == D_00246C38.toX && D_00246C38.y == D_00246C38.toY) {
            func_00222518(&pad[0], &pad[1]);
            if (pad[1] == 0.0f) {
                draw = func_001C6968();
            }
        } else {
            if (D_00246C38.x < D_00246C38.toX || D_00246C38.toX < D_00246C38.x) {
                delta[0] = D_00246C38.toX - D_00246C38.x;
                if (delta[0] > 0.0f) {
                    step[0] = -6.0f;
                    if (delta[0] < -step[0]) {
                        step[0] = -delta[0];
                    }
                } else {
                    step[0] = 6.0f;
                    if (-delta[0] < step[0]) {
                        step[0] = -delta[0];
                    }
                }
            } else {
                step[0] = 0;
            }
            if (D_00246C38.y < D_00246C38.toY || D_00246C38.toY < D_00246C38.y) {
                delta[1] = D_00246C38.toY - D_00246C38.y;
                if (delta[1] > 0.0f) {
                    step[1] = -6.0f;
                    if (delta[1] < -step[1]) {
                        step[1] = -delta[1];
                    }
                } else {
                    step[1] = 6.0f;
                    if (-delta[1] < step[1]) {
                        step[1] = -delta[1];
                    }
                }
            } else {
                step[1] = 0;
            }
            if (step[0] != 0.0f && step[1] != 0.0f) {
                if (__builtin_fabsf(delta[0]) > __builtin_fabsf(delta[1]) + __builtin_fabsf(delta[1])) {
                    step[1] *= 0.5f;
                } else if (__builtin_fabsf(delta[1]) > __builtin_fabsf(delta[0]) + __builtin_fabsf(delta[0])) {
                    step[0] *= 0.5f;
                }
            }
            D_00246C38.x -= step[0];
            D_00246C38.y -= step[1];
        }
        if (draw == 1) {
            func_001C6300();
        }
    }
}
