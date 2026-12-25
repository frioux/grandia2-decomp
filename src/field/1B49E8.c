#include "common.h"
#include "field_draw.h"

extern void func_001BF0A0(MenuWindow *window, s32 style);
extern const MenuWindow D_00240A98;

void func_001B49E8(void) {
    MenuWindow window = D_00240A98;

    func_001BF0A0(&window, 0);
}
