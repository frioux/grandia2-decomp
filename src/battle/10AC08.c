#include "common.h"
#include "slots.h"

typedef struct {
    s32 id;
    u8 pad4[0x38];
    f32 unk3C;              /* +0x3C */
    u8 pad40[8];
    s32 state;              /* +0x48 */
    u8 pad4C[0xC];
    s32 target;             /* +0x58 */
    u8 pad5C[4];
    s32 flags60;            /* +0x60 */
    u8 pad64[4];
    s32 unk68;
    u8 pad6C[0x54];
    s32 unkC0;              /* +0xC0 */
    u8 pad_c4[4];
    f32 unkC8;              /* +0xC8 */
    f32 pace;               /* +0xCC */
    u8 padD0[0xC];
    s32 unkDC;              /* +0xDC */
    s32 unkE0;
    u8 padE4[0x50];
    s32 hp;                 /* +0x134 */
    u8 pad138[0x88];
    s32 status;             /* +0x1C0 */
    u8 pad1C4[0x90];
} Unit0010AC08;

typedef struct {
    u8 pad0[0xC];
    f32 x;                  /* +0xC */
    u8 pad10[4];
    f32 z;                  /* +0x14 */
} Camera0010AC08;

extern Unit0010AC08 btlUnits[];
extern Unit0010AC08 btlEnemyUnits[];
extern Camera0010AC08 btlCameraView;
extern s32 btlActingUnit;
extern s32 btlEnemiesLeft;
extern s32 btlCameraFacingYaw;
extern s32 btlPhase;
extern void BtlSchedActStart(Unit0010AC08 *);
extern void BtlUnitSetState(Unit0010AC08 *, s32);
extern void BtlHudComboPopupAdd(s32);
extern s32 SePlay(s32, s32);

/* Ends the battle well: the enemies vanish and the party celebrates. */
void BtlForceVictory(void) {
    Unit0010AC08 *unit;
    s32 i;
    s32 first;

    for (i = 7, unit = btlEnemyUnits; i >= 0; i--, unit++) {
        if (unit->state >= 2) {
            unit->unk3C = 0.5f;
            unit->unk68 = 0;
            unit->hp = 0;
            unit->flags60 = 8;
            if (btlActingUnit == 12) {
                BtlSchedActStart(unit);
            }
            BtlUnitSetState(unit, 2);
            {
                s32 id = unit->id;

                unit->unkDC = 0x80;
                unit->unkE0 = 1;
                BtlHudComboPopupAdd(id);
            }
            unit->unkC0 = 0;
            unit->unkC8 = 1.0f;
            SePlay(0x15, 0);
            btlEnemiesLeft--;
        }
    }
    btlCameraFacingYaw = ((s32)(atan2f(btlCameraView.x, btlCameraView.z) * 65536.0 / 6.283184) - 0x8000) & 0xFFFF;
    for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
        if (unit->state >= 0x40) {
            break;
        }
    }
    BtlUnitSetState(unit, 0x83);
    first = i;
    unit->pace = 0.0f;
    unit->status &= ~6;
    unit->unk3C = 0.5f;
    for (i++, unit++; i < 4; i++, unit++) {
        if (unit->state >= 0x40) {
            unit->pace = 0.0f;
            unit->status &= ~6;
            if (i != first) {
                if (unit->state >= 0x80) {
                    BtlUnitSetState(unit, 0x82);
                } else {
                    unit->unkDC = 0x82;
                    unit->unkE0 = 0;
                }
                unit->target = first;
            }
        }
    }
    btlPhase = 0x81;
}
