#include "common.h"
#include "field_draw.h"

extern NJS_TEXANIM gMenuUpgradeTextAnim;
extern void MenuDrawScreenIcon(s32 n, f32 x, f32 y);
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);

void MenuUpgradeDrawTitle(void) {
    MenuDrawScreenIcon(4, 32.0f, 40.0f);
    MenuDrawTextCell(&gMenuUpgradeTextAnim, 1, 70.0f, 44.0f);
}
