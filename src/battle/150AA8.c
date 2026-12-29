#include "common.h"
#include "btl_actor.h"
#include "slots.h"

extern s32 btlActingUnit;
extern s32 btlHitStoredDamage;
extern s32 btlUnitCryDelay;
extern s32 SePlay(s32, ActorVec *);
extern void BtlUnitSetState(Actor *, s32);
extern void BtlUnitChangeHp(Actor *, s32, s32);
extern void BtlUnitStateResume(Actor *);

void BtlChrStateHitRecover(void *arg0) {
    s32 *temp_a2;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v1;
    if ((*((s32 *) (((u8 *) arg0) + 0x50))) == 0) {
        temp_v1 = *((s32 *) (((u8 *) arg0) + 0x54));
        switch (temp_v1) {
            case 0:
                *((f32 *) (((u8 *) arg0) + 0x3C)) = 0.5f;
                if ((*((s32 *) (((u8 *) arg0) + 0x1C0))) & 6) {
                if (btlActingUnit < 0xC) {
                    *((s32 *) (((u8 *) arg0) + 0x60)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x60))) | 8);
                }
                BtlUnitSetState(arg0, 0x42);
                return;
            }
                *((s32 *) (((u8 *) arg0) + 0x54)) = 1;
                *((s32 *) (((u8 *) arg0) + 0x60)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x60))) & 0xFFFFFFF7);
            case 1:
                temp_a2 = &(&btlUnitCryDelay)[*((s32 *) (((u8 *) arg0) + 0))];
                temp_a1 = *temp_a2;
                if ((temp_a1 > 0) && (btlActingUnit == 0xC)) {
                *temp_a2 = temp_a1 - 1;
                if ((&btlUnitCryDelay)[*((s32 *) (((u8 *) arg0) + 0))] <= 0) {
                    SePlay((*(*((s32 **) (((u8 *) arg0) + 0x120)))) + 0x25E, arg0 + 0x80);
                }
            }
                if ((*((f32 *) (((u8 *) arg0) + 0x38))) == (*((f32 *) (((u8 *) arg0) + 0x40)))) {
                temp_a0 = *((s32 *) (((*((s32 *) (((u8 *) arg0) + 0))) * 4) + ((u8 *) (&btlHitStoredDamage))));
                if (temp_a0 > 0) {
                    BtlUnitChangeHp(arg0, (s32) (((((f32) (*((s32 (**)()) syRandSlot))()) * 0.000030517578f) * 5.0f) + 5.5f), 7);
                    return;
                }
                BtlUnitStateResume(arg0);
            }
                break;
        }
    }
}
