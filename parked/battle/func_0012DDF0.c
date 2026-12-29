/* Parked: score 25. One register in the check of the last group differs. */
#include "common.h"

typedef struct {
    s32 state;
    f32 level;
    f32 value;
    f32 unkC;
} Fade0012DDF0;

typedef struct {
    s32 id;
    u8 pad4[0x1BC];
    u32 status;             /* +0x1C0 */
} Unit0012DDF0;

extern Fade0012DDF0 fxStatusIcons[][8];
extern Fade0012DDF0 D_0016EAC8[][8];
extern Fade0012DDF0 D_0016EAE8[][8];
extern void FxStatusIconSetActive(Fade0012DDF0 *, s32);
extern void FxStatusIconMove(Fade0012DDF0 *, f32);

/* Shows and stacks the icons of what ails a unit. */
void FxStatusIconsUpdate(Unit0012DDF0 *unit) {
    u32 status = unit->status;
    f32 y = 0.0f;

    FxStatusIconSetActive(&fxStatusIcons[unit->id][0], status & 1);
    FxStatusIconSetActive(&fxStatusIcons[unit->id][1], status & 0x10);
    FxStatusIconSetActive(&fxStatusIcons[unit->id][2], status & 2);
    FxStatusIconSetActive(&fxStatusIcons[unit->id][3], status & 4);
    FxStatusIconSetActive(&fxStatusIcons[unit->id][4], status & 8);
    FxStatusIconSetActive(&fxStatusIcons[unit->id][5], status & 0x20);
    FxStatusIconSetActive(&fxStatusIcons[unit->id][6], status & 0x40);
    FxStatusIconMove(&fxStatusIcons[unit->id][0], y);
    FxStatusIconMove(&fxStatusIcons[unit->id][1], y);
    if (fxStatusIcons[unit->id][0].state > 0 || fxStatusIcons[unit->id][1].state > 0) {
        y = 40.0f;
    }
    FxStatusIconMove(&fxStatusIcons[unit->id][2], y);
    FxStatusIconMove(&fxStatusIcons[unit->id][3], y);
    if (fxStatusIcons[unit->id][2].state > 0 || fxStatusIcons[unit->id][3].state > 0) {
        y += 40.0f;
    }
    FxStatusIconMove(&fxStatusIcons[unit->id][4], y);
    if (fxStatusIcons[unit->id][4].state > 0) {
        y += 40.0f;
    }
    FxStatusIconMove(&fxStatusIcons[unit->id][5], y);
    if (fxStatusIcons[unit->id][5].state > 0) {
        y += 40.0f;
    }
    FxStatusIconMove(&fxStatusIcons[unit->id][6], y);
    NO_TAIL_CALL();
}
