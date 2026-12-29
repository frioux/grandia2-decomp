#include "common.h"
#include "field_draw.h"

/* one of the four member panels that slide on and off the screen */
typedef struct {
    u32 state; /* MENU_PANEL_* */
    s32 unk4;
    s32 timer;
    f32 alpha;
    NJS_POINT2 pos;
    NJS_POINT2 from; /* where the running slide began */
} MenuPanel;

extern MenuPanel gMenuMemberPanels[4];

/* steps the panels' slides */
void MenuMemberPanelsMove(void) {
    MenuPanel *panel;
    s32 i;

    for (i = 0, panel = gMenuMemberPanels; i < 4; i++, panel++) {
        switch (panel->state) {
        case 0:
            if (panel->timer == 0) {
                panel->alpha = 0.0f;
                switch (i) {
                case 0:
                    panel->pos.x = -148.0f;
                    panel->pos.y = 48.0f;
                    break;
                case 1:
                case 2:
                    panel->pos.x = i * 148.0f + 24.0f;
                    panel->pos.y = -72.0f;
                    break;
                case 3:
                    panel->pos.x = 640.0f;
                    panel->pos.y = 48.0f;
                    break;
                }
                panel->timer = 1;
            }
            break;
        case 1:
            if (panel->timer == 0) {
                panel->timer = 1;
                panel->pos.y = -72.0f;
                panel->alpha = 0.0f;
                panel->pos.x = i * 148.0f + 24.0f;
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
                panel->pos.x = panel->from.x + (x - panel->from.x) * t;
                panel->pos.y = panel->from.y + (48.0f - panel->from.y) * t;
            } else if (panel->timer == 16) {
                panel->timer = 17;
                panel->pos.y = 48.0f;
                panel->pos.x = i * 148.0f + 24.0f;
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
                panel->pos.x = panel->from.x + (x - panel->from.x) * t;
                panel->pos.y = panel->from.y + (48.0f - panel->from.y) * t;
            } else if (panel->timer == 16) {
                panel->pos.x = 136.0f;
                panel->pos.y = 48.0f;
                panel->timer = 17;
            }
            break;
        case 18:
            switch (i) {
            case 0:
                panel->pos.x -= panel->timer;
                if (panel->pos.x < -148.0f) {
                    panel->state = 0;
                }
                break;
            case 1:
            case 2:
                panel->pos.y -= panel->timer;
                if (panel->pos.y < -72.0f) {
                    panel->state = 0;
                }
                break;
            case 3:
                panel->pos.x += panel->timer;
                if (panel->pos.x > 640.0f) {
                    panel->state = 0;
                }
                break;
            }
            panel->timer++;
            break;
        }
    }
}
