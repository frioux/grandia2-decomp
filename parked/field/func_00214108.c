/* score 885 - 1 instructions fewer than the disc, so the shape of the code differs */
#pragma cc 991111-01
#include "common.h"

typedef struct  {
    u8 pad0[0x58];
    s32 heading;
} S212DB8;
typedef struct  {
    s32 unk0;
    s32 flags;
    u8 pad8[8];
    f32 min;
    f32 max;
} S214050;
typedef struct  {
    u8 pad0[0x18];
    u16 buttons;
    u16 pressed;
} S221EC8Pad;
extern S221EC8Pad *gFieldPad;
extern s32 func_001FCDE8(void);
extern S214050 *func_001FCDD8(void);
extern S212DB8 *func_00212DB8(void);

f32 func_00214108(void) {
    s32 mode;
    S214050 *limits;
    f32 angle;
    f32 edge;
    f32 over;
    f32 scale;
    mode = func_001FCDE8();
    limits = func_001FCDD8();
    angle = (func_00212DB8()->heading * 360.0) / 65536.0;
    scale = 1.0f;
    if ((mode != 4) && (!(limits->flags & 0x10))) {
        return scale;
    }
    if (gFieldPad->pressed > gFieldPad->buttons) {
        edge = limits->max;
        do {
        }
        while (0);
        if ((edge < limits->min) && (0.0f <= angle)) {
            angle -= 360.0f;
        }
        if (angle < edge) {
            over = edge - angle;
        } else {
            return scale;
        }
    } else {
        edge = limits->min;
        do {
            if ((limits->max < edge) && (angle < 0.0f)) {
                angle += 360.0f;
            }
        }
        while (0);
        if (edge < angle) {
            over = angle - edge;
        } else {
            return scale;
        }
    }
    if (over < 20.0f) {
        scale = over / 20.0f;
    }
    return scale;
}
