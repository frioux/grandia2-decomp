#include "common.h"
#include "field_draw.h"

typedef struct {
    NJS_TEXANIM cell[2];
} MenuTitleAnim;
extern const MenuTitleAnim gMenuTacticsTitleAnim;
extern void MenuDrawScreenIcon(s32 n, f32 x, f32 y);
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);

void MenuTacticsDrawPage(void) {
    MenuTitleAnim anim = gMenuTacticsTitleAnim;

    MenuDrawScreenIcon(6, 32.0f, 40.0f);
    MenuDrawTextCell(anim.cell, 1, 70.0f, 44.0f);
}
