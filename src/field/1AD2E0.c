#pragma oldas
#pragma nosched
#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    f32 x;
    f32 y;
    s32 unk14;
    s32 unk18;
} Place;

extern Place D_00240178;

void MenuDrawHelpWindow(void);

void MenuTopDrawWindows(void) {
    Place place = D_00240178;

    MenuDrawHelpWindow();
}
