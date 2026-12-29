#include "common.h"

typedef struct {
    s32 index;
    u8 unk4[0x7C];
    f32 position[3];
    u8 unk8C[0x254 - 0x8C];
} Unit;

typedef struct {
    u8 unk0[0x58];
    s32 target;
} Chooser;

typedef struct {
    s32 unk0;
    s32 blink;
    u8 unk8[0x10];
    Chooser *chooser;
    u8 unk1C[0x20];
    s32 moved;
    s32 cursor;
    s32 units[12];
    s32 count;
    u8 unk78[4];
    f32 *position;
    u8 unk80[0x48];
    s32 moves[12];
} Target;

extern Target *btlTargetMenu;
extern u32 btlPadPressed;
extern u32 btlUnitMask;
extern f32 btlUnitBlend[];
extern Unit btlUnits[];
extern void SePlay(s32, f32 *);
extern void BtlCaptionShow(Unit *, s32);
extern void IpGaugeSetTargets(void);

void BtlTargetMenuSelectInput(void) {
    f32 alpha;
    Chooser *chooser;
    Unit *unit;
    u32 bit;
    s32 i;

    if (++btlTargetMenu->blink >= 0x20) {
        btlTargetMenu->blink = 0;
    }
    if (btlTargetMenu->blink < 0x10) {
        alpha = btlTargetMenu->blink * 0.03125f;
    } else {
        alpha = (0x20 - btlTargetMenu->blink) * 0.03125f;
    }
    if (btlTargetMenu->count >= 0xD) {
        {
            Unit *u = &btlUnits[11];
            u32 flags = btlUnitMask;
            for (bit = 0x800; bit != 0; bit >>= 1, u--) {
                if (flags & bit) {
                    btlUnitBlend[u->index] = alpha;
                }
            }
        }
        return;
    }
    chooser = btlTargetMenu->chooser;
    if (btlPadPressed & 0x40) {
        if (--btlTargetMenu->cursor < 0) {
            btlTargetMenu->cursor = btlTargetMenu->count - 1;
        }
    } else if (btlPadPressed & 0x80) {
        if (++btlTargetMenu->cursor >= btlTargetMenu->count) {
            btlTargetMenu->cursor = 0;
        }
    }
    unit = &btlUnits[chooser->target];
    if (chooser->target != btlTargetMenu->units[btlTargetMenu->cursor]) {
        SePlay(1, 0);
        alpha = 0.0f;
        {
            s32 next = btlTargetMenu->units[btlTargetMenu->cursor];

            chooser->target = next;
            btlTargetMenu->moved = 3;
            unit = &btlUnits[next];
        }
        BtlCaptionShow(unit, btlTargetMenu->moves[unit->index]);
        btlTargetMenu->position = unit->position;
        btlTargetMenu->blink = 0;
    }
    IpGaugeSetTargets();
    btlUnitBlend[unit->index] = alpha;
}
