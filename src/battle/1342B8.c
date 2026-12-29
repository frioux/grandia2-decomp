#include "common.h"
#include "slots.h"

typedef struct {
    s32 state;
    f32 level;
    f32 value;
    f32 unkC;
} Fade001342B8;

typedef struct {
    s32 state;                  /* +0x0 */
    s32 value;
    s32 count;                  /* +0x8 */
    f32 shown;                  /* +0xC */
    f32 x, y;                   /* +0x10 */
    f32 from_x, from_y;         /* +0x18 */
    f32 jitter_x, jitter_y;     /* +0x20 */
    f32 hp, mp, sp;             /* +0x28 */
    Fade001342B8 icons[8];      /* +0x34 */
} Panel001342B8;

typedef struct {
    u8 pad0[0xC];
    s32 hp_max;                 /* +0xC */
    s32 hp;
    s32 mp_max;                 /* +0x14 */
    s32 mp;
    s32 sp_max;                 /* +0x1C */
    s32 sp;
    u8 pad24[0x78];
    s32 status;                 /* +0x9C */
    u8 padA0[0x1B4];
} Vital001342B8;

typedef struct {
    u8 pad0[0x48];
    s32 state;                  /* +0x48 */
    u8 pad4C[0x174];
    s32 status;                 /* +0x1C0 */
    u8 pad1C4[0x90];
} Unit001342B8;

typedef struct {
    s32 state;
    f32 scroll;
    f32 level;
} Shared001342B8;

extern Unit001342B8 D_00161B18_[] asm("btlUnits");
extern Vital001342B8 btlUnitSheets[];
extern Panel001342B8 btlIpPanels[];
extern s32 btlIpPanelShake[];
extern s32 btlRageDisabled;
extern f32 btlChar3Gauge;
extern Shared001342B8 btlRageGaugeView;
extern void IpPanelStatusIconSetActive(Fade001342B8 *, s32);
extern void IpPanelStatusIconMove(Fade001342B8 *, f32);
extern f32 fabsf(f32);

#define BAR(bar, value, max)                        \
    if (max > 0) {                                  \
        r = (f32)value / (f32)max;                \
        d = bar - r;                                \
        if (fabsf(d) < 0.01f) {                     \
            bar = r;                                \
        } else if (d > 0.0f) {                      \
            bar += -0.01f;                          \
        } else {                                    \
            bar += 0.01f;                           \
        }                                           \
    }

/* Moves the party's panels: their places, bars and status icons. */
void IpPanelFrameUpdate(void) {
    f32 r;
    f32 d;
    Panel001342B8 *panel;
    Vital001342B8 *vital;
    s32 i;
    s32 status;
    f32 t;
    f32 tb;
    f32 tx;
    f32 step;
    f32 at;

    for (i = 0, panel = btlIpPanels; i < 4; i++, panel++) {
        if (D_00161B18_[i].state >= 2) {
            switch (panel->state) {
            case 0:
                if (panel->count == 0) {
                    panel->shown = 0.0f;
                    switch (i) {
                    case 0:
                        panel->x = -160.0f;
                        panel->y = 32.0f;
                        break;
                    case 1:
                    case 2:
                        panel->x = i * 160.0f + 8.0f;
                        panel->y = -80.0f;
                        break;
                    case 3:
                        panel->x = 640.0f;
                        panel->y = 32.0f;
                        break;
                    }
                    panel->count = 1;
                }
                break;
            case 1:
                if (panel->count == 0) {
                    panel->count = 1;
                    panel->y = -80.0f;
                    panel->shown = 0.0f;
                    panel->x = i * 160.0f + 8.0f;
                }
                break;
            case 16:
                if (panel->count < 16) {
                    tx = i * 160.0f + 8.0f;
                    if (panel->count == 0) {
                        panel->shown = 1.0f;
                    }
                    t = ++panel->count * 0.0625f;
                    panel->x = panel->from_x + (tx - panel->from_x) * t;
                    panel->y = panel->from_y + (32.0f - panel->from_y) * t;
                } else if (panel->count == 16) {
                    panel->count = 17;
                    panel->y = 32.0f;
                    panel->x = i * 160.0f + 8.0f;
                }
                break;
            case 17:
                if (panel->count < 16) {
                    if (panel->count == 0) {
                        panel->shown = 1.0f;
                    }
                    tx = 136.0f;
                    tb = ++panel->count * 0.0625f;
                    panel->x = panel->from_x + (tx - panel->from_x) * tb;
                    panel->y = panel->from_y + (32.0f - panel->from_y) * tb;
                } else if (panel->count == 16) {
                    panel->x = 136.0f;
                    panel->y = 32.0f;
                    panel->count = 17;
                }
                break;
            case 18:
                switch (i) {
                case 0:
                    panel->x -= panel->count;
                    if (panel->x < -160.0f) {
                        panel->state = 0;
                    }
                    break;
                case 1:
                case 2:
                    panel->y -= panel->count;
                    if (panel->y < -80.0f) {
                        panel->state = 0;
                    }
                    break;
                case 3:
                    panel->x += panel->count;
                    if (640.0f < panel->x) {
                        panel->state = 0;
                    }
                    break;
                }
                panel->count++;
                break;
            }
            vital = &btlUnitSheets[i];
            BAR(panel->hp, vital->hp, vital->hp_max)
                BAR(panel->mp, vital->mp, vital->mp_max)
                BAR(panel->sp, vital->sp, vital->sp_max)
                status = D_00161B18_[i].status;
            IpPanelStatusIconSetActive(&panel->icons[0], status & 0x80);
            IpPanelStatusIconSetActive(&panel->icons[1], status & 1);
            IpPanelStatusIconSetActive(&panel->icons[2], status & 0x10);
            IpPanelStatusIconSetActive(&panel->icons[3], status & 2);
            IpPanelStatusIconSetActive(&panel->icons[4], status & 4);
            IpPanelStatusIconSetActive(&panel->icons[5], status & 8);
            IpPanelStatusIconSetActive(&panel->icons[6], status & 0x20);
            IpPanelStatusIconSetActive(&panel->icons[7], status & 0x40);
            at = 0.0f;
            if (panel->icons[0].state > 0 || panel->icons[1].state > 0 || panel->icons[2].state > 0) {
                at += 1.0f;
            }
            if (panel->icons[3].state > 0 || panel->icons[4].state > 0) {
                at += 1.0f;
            }
            if (panel->icons[5].state > 0) {
                at += 1.0f;
            }
            if (panel->icons[6].state > 0) {
                at += 1.0f;
            }
            if (panel->icons[7].state > 0) {
                at += 1.0f;
            }
            step = 10.0f; step *= 1.0f - (5.0f - at) / 5.0f; step = 24.0f - step;
            at = 0.0f;
            IpPanelStatusIconMove(&panel->icons[0], at);
            IpPanelStatusIconMove(&panel->icons[1], at);
            IpPanelStatusIconMove(&panel->icons[2], at);
            if (panel->icons[0].state > 0 || panel->icons[1].state > 0 || panel->icons[2].state > 0) {
                at += step;
            }
            IpPanelStatusIconMove(&panel->icons[3], at);
            IpPanelStatusIconMove(&panel->icons[4], at);
            if (panel->icons[3].state > 0 || panel->icons[4].state > 0) {
                at += step;
            }
            IpPanelStatusIconMove(&panel->icons[5], at);
            if (panel->icons[5].state > 0) {
                at += step;
            }
            IpPanelStatusIconMove(&panel->icons[6], at);
            if (panel->icons[6].state > 0) {
                at += step;
            }
            IpPanelStatusIconMove(&panel->icons[7], at);
            if (btlIpPanelShake[i] > 0) {
                if (!(btlIpPanelShake[i] & 1)) {
                    panel->jitter_x = ((f32)syRand() * 0.000030517578125f - 0.5f) * (f32)btlIpPanelShake[i] * 0.625f;
                    if (btlIpPanelShake[i] & 2) {
                        panel->jitter_y = (f32)-btlIpPanelShake[i] * 0.25f;
                    } else {
                        panel->jitter_y = (f32)btlIpPanelShake[i] * 0.25f;
                    }
                }
                if (--btlIpPanelShake[i] <= 0) {
                    panel->jitter_x = panel->jitter_y = 0.0f;
                }
            }
        }
    }
    if (btlRageDisabled == 0) {
        switch (btlRageGaugeView.state) {
        case 0:
            btlRageGaugeView.level = btlChar3Gauge * 0.01f;
            if (0.9f < btlRageGaugeView.level) {
                btlRageGaugeView.level = 1.0f;
            } else {
                btlRageGaugeView.level *= 1.1111112f;
            }
            btlRageGaugeView.scroll += btlRageGaugeView.level * 0.125f + 0.03125f;
            while (8.0f < btlRageGaugeView.scroll) {
                btlRageGaugeView.scroll -= 8.0f;
            }
            break;
        case 1:
            if (btlRageGaugeView.level < 1.0f) {
                btlRageGaugeView.level += 0.03125f;
                if (1.0f < btlRageGaugeView.level) {
                    btlRageGaugeView.level = 1.0f;
                }
            }
            break;
        case 2:
            break;
        case 3:
            btlRageGaugeView.level -= 0.015625f;
            if (btlRageGaugeView.level <= 0.0f) {
                btlRageGaugeView.level = 0.0f;
                btlRageGaugeView.state = 0;
            }
            break;
        }
    }
}
