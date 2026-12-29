#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

typedef struct {
    s32 unk0;
    u8 pad4[0xC];
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    u8 pad20[0x28];
    s32 state;
    u8 pad4C[0x208];
} Unit0011B6A0;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 timer;
} Unk001656D0;

extern s32 btlPhase;
extern s32 btlActingUnit;
extern s32 btlUnitBlend[];
extern Unk001656D0 btlChar3Gauge;
extern void BtlStartUpdate(void);
extern void BtlStartDraw(void);
extern void BtlResultDraw(void);
extern void EnvShadowDraw(void);
extern void UnitDraw(Actor *);
extern void BtlResultUpdate(void);
extern void UnitTurnTick(Unit0011B6A0 *);

void BtlUpdate(void) {
    s32 i;
    s32 j;
    s32 *seen;
    Unit0011B6A0 *unit;

    switch (btlPhase) {
    case 1:
        BtlStartUpdate();
        break;
    case 2:
        BtlResultUpdate();
        break;
    }
    seen = btlUnitBlend;
    for (j = 11; j >= 0; j--) {
        *seen++ = 0;
    }
    unit = (Unit0011B6A0 *)btlUnits;
    for (i = 11; i >= 0; i--) {
        unit->unk10 = unit->unk14 = unit->unk18 = unit->unk1C = 0.0f;
        unit++;
    }
    unit = (Unit0011B6A0 *)btlUnits;
    for (i = 0; i < 12; i++) {
        if (unit->state >= 2) {
            UnitTurnTick(unit);
        }
        unit++;
    }
    if (btlChar3Gauge.timer >= 2 && btlPhase == 0x80 && btlActingUnit == i) {
        btlChar3Gauge.timer--;
    }
}

/* Draws what lies over the battle in its closing states, and the actors. */
void BtlDraw(void) {
    s32 i;
    Actor *unit;

    switch (btlPhase) {
    case 0:
        return;
    case 1:
        BtlStartDraw();
        break;
    case 2:
        BtlResultDraw();
        break;
    }
    njControl3D(0x2500);
    EnvShadowDraw();
    for (i = 11, unit = btlUnits; i >= 0; i--, unit++) {
        if (unit->life >= 2) {
            UnitDraw(unit);
        }
    }
    njControl3D(0x100);
}
