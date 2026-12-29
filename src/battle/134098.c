#include "common.h"

typedef struct {
    s32 a, b;
} Pair134098;

typedef struct {
    s32 kind;
    s32 value;
    f32 timer;
    u8 padC[4];
    Pair134098 from;
    Pair134098 to;
    u8 pad20[0x94];
} Panel134098;

typedef struct {
    s32 value;
    s32 unk4;
    f32 timer;
} Shared134098;

extern Panel134098 btlIpPanels[];
extern Shared134098 btlRageGaugeView;

/* Puts a value on one unit's panel, or on all of them, or on the shared one. */
void IpPanelSetMode(s32 unit, s32 kind, s32 value) {
    Panel134098 *panel;
    s32 i;

    if (unit == 12) {
        btlRageGaugeView.value = value;
        if (value == 1) {
            btlRageGaugeView.timer = 0;
        } else if (value > 0) {
            if (value < 4) {
                btlRageGaugeView.timer = 1.0f;
            }
        }
    } else if (unit < 4) {
        panel = &btlIpPanels[unit];
        i = 3;
    } else {
        panel = btlIpPanels;
        i = 0;
    }
    for (; i < 4; i++, panel++) {
        if (panel->kind != kind) {
            panel->kind = kind;
            panel->timer = 0;
            panel->to = panel->from;
        }
        panel->value = value;
    }
}
