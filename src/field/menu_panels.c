/* The member panels beside the menu pages: showing and moving them. */
#include "common.h"
#include "field_draw.h"

/* one of the four member panels that slide on and off the screen */
typedef struct {
    u32 state;
    s32 unk4;
    s32 timer;
    f32 alpha;
    NJS_POINT2 pos;
    NJS_POINT2 from;
} MenuPanel;

extern s32 gMenuMemberPanelFlags;
extern MenuPanel gMenuMemberPanels[4];

void MenuMemberPanelsMove(void);

/* all four off the screen */
void MenuMemberPanelsInit(void) {
    s32 i;

    gMenuMemberPanelFlags = 0x101E;
    for (i = 0; i < 4; i++) {
        gMenuMemberPanels[i].state = 0;
        gMenuMemberPanels[i].unk4 = 1;
    }
    MenuMemberPanelsMove();
}

/* shows the panels with a nonzero argument; 0x1000 of the flags hides them */
void MenuMemberPanelsShow(s32 arg0) {
    if (arg0 == 0) {
        gMenuMemberPanelFlags |= 0x1000;
        return;
    }
    gMenuMemberPanelFlags &= 0xFFF;
}

/* sets one panel's state, or all four's with slot 4; a new state restarts the slide */
void MenuMemberPanelSetState(s32 slot, s32 state, s32 value) {
    MenuPanel *entry;
    s32 i;

    if (slot < 4) {
        entry = &gMenuMemberPanels[slot];
        i = 3;
    } else {
        i = 0;
        entry = gMenuMemberPanels;
    }
    for (; i < 4; i++, entry++) {
        if (entry->state != state) {
            entry->state = state;
            entry->timer = 0;
            entry->from = entry->pos;
        }
        entry->unk4 = value;
    }
}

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
