#include "common.h"
#include "field_pad.h"
#pragma cc 991111-01

typedef struct {
    u8 pad0[0x58];
    s32 heading;
} S212DB8;
typedef struct {
    s32 unk0;
    s32 flags;
    u8 pad8[8];
    f32 min;
    f32 max;
} S214050;
extern s32 FieldCamGetZoomMode(void);
extern S214050 *FldCamConfigGet(void);
extern S212DB8 *CamGet(void);

f32 CamEdgeFade(void) {
    s32 mode;
    S214050 *limits;
    f32 angle;
    f32 edge;
    f32 over;

    mode = FieldCamGetZoomMode();
    limits = FldCamConfigGet();
    angle = CamGet()->heading * 360.0 / 65536.0;
    edge = 1.0f;
    if (mode != 4 && !(limits->flags & 0x10)) {
        return edge;
    }
    if (gFieldPad->buttonsPressed > gFieldPad->buttons) {
        if (limits->max < limits->min && angle >= 0.0f) {
            angle -= 360.0f;
        }
        if (angle < limits->max) {
            over = limits->max - angle;
            if (over < 20.0f) {
                edge = over / 20.0f;
            }
        }
    } else {
        if (limits->max < limits->min && angle < 0.0f) {
            angle += 360.0f;
        }
        if (angle > limits->min) {
            over = angle - limits->min;
            if (over < 20.0f) {
                edge = over / 20.0f;
            }
        }
    }
    return edge;
}
