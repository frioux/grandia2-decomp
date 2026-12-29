#include "common.h"
#include "field_draw.h"

extern void MenuMemberPanelsMove();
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

void MenuMemberPanelsInit(void) {
    s32 i;

    gMenuMemberPanelFlags = 0x101E;
    for (i = 0; i < 4; i++) {
        gMenuMemberPanels[i].state = 0;
        gMenuMemberPanels[i].unk4 = 1;
    }
    MenuMemberPanelsMove();
}
