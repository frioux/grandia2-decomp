#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    NJS_TEXANIM anim[12];
} MenuAnims;

typedef struct {
    s32 unk0[14];
} Unused;

typedef struct {
    u8 unk0[0x98];
    s32 current;
} MenuState;


extern MenuAnims gMenuTacticsChoiceAnims;
extern Unused gMenuTacticsUnused;
extern NJS_TEXLIST gMenuTexList;
extern MovingWindow *gMovingWindows;
extern MenuState gMenuState;
extern s32 gMenuTacticsLastChosen; /* the screen drawn last */
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawScreenIcon(s32 n, f32 x, f32 y);

/* the title and the eight choices of one of the menu's screens */
void MenuTacticsDrawChoices(s32 chosen) {
    NJS_SPRITE sprite;
    Unused unused = gMenuTacticsUnused;
    MenuAnims anims = gMenuTacticsChoiceAnims;
    s32 current = gMenuState.current;
    MovingWindow *window = gMovingWindows;
    s32 i;
    s32 j;

    njSetPaletteBankNumG(0x89000002, 0);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = anims.anim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    if (chosen != 0 || gMenuTacticsLastChosen != 0) {
        MenuDrawScreenIcon(6, 32.0f, 40.0f);
        MenuDrawTextCell(anims.anim, 1, 70.0f, 44.0f);
    }
    if (window[1].window.unk0 == 1 || window[1].frames != 0) {
        for (j = 0; j < 2; j++) {
            for (i = 0; i < 4; i++) {
                if (current == j * 4 + i && (chosen == 0x11 || chosen == 0x20)) {
                    njSetPaletteBankNumG(0x89000002, 0);
                } else {
                    njSetPaletteBankNumG(0x89000002, 0x20);
                }
                MenuDrawCell(anims.anim, j * 4 + i + 2, window[1].window.x + j * 144, window[1].window.y + i * 32);
            }
        }
        njSetPaletteBankNumG(0x89000002, 0);
    }
    gMenuTacticsLastChosen = chosen;
}
