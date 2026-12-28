#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x4C];
    s32 unk4C;
} MenuState;

typedef struct {
    MenuWindow windows[9];
} MenuLayout;
#define sysMemcpy (((void *(**)(void *, void *, s32))memcpySlot)[0])
extern MenuLayout D_002404B8;
extern MenuState gMenuState;
extern u16 gMenuPage;
extern MovingWindow *gMovingWindows;
extern void func_001B9070(void);
extern void func_001BF0A0(MenuWindow *window, s32 style);
extern void func_001BF8F8(MenuWindow *window, s32 style);
extern void func_001BFD38(MovingWindow *window, s32 style);

void func_001B0548(void) {
    MenuLayout layout = D_002404B8;
    MovingWindow moving;
    s32 hidden = gMenuState.unk4C;
    MovingWindow *panels = gMovingWindows;

    switch (gMenuPage) {
    case 0x3000:
        func_001B9070();
        func_001BF0A0(&layout.windows[7], 0);
        break;
    case 0x3100:
    case 0x3110:
        sysMemcpy(&moving, &panels[1], sizeof(MovingWindow));
        moving.window.height = 0;
        moving.window.y += 136.0f;
        func_001BFD38(&moving, 0);
        func_001BF0A0(&layout.windows[1], 0);
        func_001BF8F8(&layout.windows[4], 0);
        if (hidden == 0) {
            func_001BF8F8(&layout.windows[5], 0);
            func_001BF8F8(&layout.windows[6], 0);
        }
        func_001BF0A0(&layout.windows[2], 0);
        break;
    }
}
