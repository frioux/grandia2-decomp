#include "common.h"
#include "field_draw.h"

extern s32 gMenuMemberPanelFlags;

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

void MenuMemberPanelsShow(s32 arg0) {
    if (arg0 == 0) {
        gMenuMemberPanelFlags |= 0x1000;
        return;
    }
    gMenuMemberPanelFlags &= 0xFFF;
}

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
