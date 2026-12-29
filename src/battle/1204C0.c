#include "common.h"
#include "slots.h"

typedef struct {
    s32 state;
    u8 unk4[0x28];
} Slot;

extern Slot fxHitSlots[];
extern void FxHitRingSlotDraw(Slot *slot);
extern void FxHitSparksSlotDraw(Slot *slot);
extern void FxHitFlashSlotDraw(Slot *slot);

void FxHitDraw(void) {
    Slot *slot = fxHitSlots;
    s32 i;

    for (i = 0; i < 12; i++, slot++) {
        if (slot->state != 0) {
            switch (slot->state) {
            case 1:
                FxHitRingSlotDraw(slot);
                break;
            case 2:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                FxHitSparksSlotDraw(slot);
                break;
            case 3:
                FxHitFlashSlotDraw(slot);
                break;
            }
        }
    }
    /* a 64-bit result keeps v0 taken for the second call, as the disc does */
    (*(s64 (**)(s32, s32))njColorBlendingModeSlot)(0, 8);
    njColorBlendingMode(1, 6);
}
