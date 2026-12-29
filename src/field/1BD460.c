#include "common.h"

/* one of the four panels that slide on and off the screen */
typedef struct {
    u32 state;
    s32 unk4;
    s32 timer;
    f32 alpha;
    f32 x;
    f32 y;
    f32 startX;
    f32 startY;
} Panel;

extern Panel gMenuMemberPanels[];

/* steps the panels' slides */
void MenuMemberPanelsMove(void) {
    Panel *panel;
    s32 i;

    for (i = 0, panel = gMenuMemberPanels; i < 4; i++, panel++) {
        switch (panel->state) {
        case 0:
            if (panel->timer == 0) {
                panel->alpha = 0.0f;
                switch (i) {
                case 0:
                    panel->x = -148.0f;
                    panel->y = 48.0f;
                    break;
                case 1:
                case 2:
                    panel->x = i * 148.0f + 24.0f;
                    panel->y = -72.0f;
                    break;
                case 3:
                    panel->x = 640.0f;
                    panel->y = 48.0f;
                    break;
                }
                panel->timer = 1;
            }
            break;
        case 1:
            if (panel->timer == 0) {
                panel->timer = 1;
                panel->y = -72.0f;
                panel->alpha = 0.0f;
                panel->x = i * 148.0f + 24.0f;
            }
            break;
        case 16:
            if (panel->timer < 16) {
                f32 x = i * 148.0f + 24.0f;
                f32 t;

                if (panel->timer == 0) {
                    panel->alpha = 1.0f;
                }
                panel->timer++;
                t = panel->timer * 0.0625f;
                panel->x = panel->startX + (x - panel->startX) * t;
                panel->y = panel->startY + (48.0f - panel->startY) * t;
            } else if (panel->timer == 16) {
                panel->timer = 17;
                panel->y = 48.0f;
                panel->x = i * 148.0f + 24.0f;
            }
            break;
        case 17:
            if (panel->timer < 16) {
                f32 t;
                f32 x;

                if (panel->timer == 0) {
                    panel->alpha = 1.0f;
                }
                x = 136.0f;
                panel->timer++;
                t = panel->timer * 0.0625f;
                panel->x = panel->startX + (x - panel->startX) * t;
                panel->y = panel->startY + (48.0f - panel->startY) * t;
            } else if (panel->timer == 16) {
                panel->x = 136.0f;
                panel->y = 48.0f;
                panel->timer = 17;
            }
            break;
        case 18:
            switch (i) {
            case 0:
                panel->x -= panel->timer;
                if (panel->x < -148.0f) {
                    panel->state = 0;
                }
                break;
            case 1:
            case 2:
                panel->y -= panel->timer;
                if (panel->y < -72.0f) {
                    panel->state = 0;
                }
                break;
            case 3:
                panel->x += panel->timer;
                if (panel->x > 640.0f) {
                    panel->state = 0;
                }
                break;
            }
            panel->timer++;
            break;
        }
    }
}
