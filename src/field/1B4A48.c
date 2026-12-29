#include "common.h"
#include "field_draw.h"

typedef struct {
    NJS_TEXANIM anim[3];
} PageAnims;

typedef struct {
    s32 length[4][2];
} Lengths;

extern MenuWindow gMenuOptionsWindowPlace;
extern PageAnims gMenuOptionsPageAnims;
extern Lengths gMenuOptionsChoiceLengths;
extern NJS_TEXANIM gMenuDigitAnim[];
extern s32 gMenuOptionsCursor;
extern s32 gMenuOptionValues[4];
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawScreenIcon(s32 n, f32 x, f32 y);
extern void MenuDrawHighlightBar(f32 x, f32 y, s32 width, s32 height);

void MenuOptionsDrawPage(void) {
    MenuWindow window = gMenuOptionsWindowPlace;
    PageAnims anims = gMenuOptionsPageAnims;
    Lengths lengths = gMenuOptionsChoiceLengths;
    s32 row = gMenuOptionsCursor;
    s32 i;
    MenuDrawCell(gMenuDigitAnim, 32, window.x + 88.0f, window.y + 16.0f);
    if (row == 0) {
        MenuDrawCell(gMenuDigitAnim, 32, window.x + 375.0f, window.y + 324.0f);
    }
    MenuDrawScreenIcon(7, 32.0f, 40.0f);
    MenuDrawTextCell(anims.anim, 1, 70.0f, 44.0f);
    anims.anim[2].texid = 1;
    for (i = 0; i < 4; i++) {
        MenuDrawTextCell(anims.anim, 2, window.x + 8.0f, (window.y + 16.0f) + (i * 72.0f));
        anims.anim[2].texid++;
        MenuDrawTextCell(anims.anim, 2, window.x + 8.0f, (window.y + 40.0f) + (i * 72.0f));
        anims.anim[2].texid++;
        MenuDrawTextCell(anims.anim, 2, window.x + 280.0f, (window.y + 28.0f) + (i * 72.0f));
        anims.anim[2].texid++;
        MenuDrawHighlightBar((window.x + 280.0f) + (gMenuOptionValues[i] * (12 * (lengths.length[i][0] + 1))), (window.y + 28.0f) + (i * 72), lengths.length[i][gMenuOptionValues[i]] * 12, 24);
    }
    MenuDrawHighlightBar(window.x + 8.0f, window.y + 16.0f + row * 72, 192, 48);
}
