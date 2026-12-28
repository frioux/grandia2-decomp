#include "common.h"
#include "slots.h"

typedef struct {
    s32 state;
    u8 unk4[0x28];
} Slot;

extern Slot D_0016D2C8[];
extern void func_0011F9C0(Slot *slot);
extern void func_0011FFB8(Slot *slot);
extern void func_00120298(Slot *slot);

void func_001204C0(void) {
    Slot *slot = D_0016D2C8;
    s32 i;

    for (i = 0; i < 12; i++, slot++) {
        if (slot->state != 0) {
            switch (slot->state) {
            case 1:
                func_0011F9C0(slot);
                break;
            case 2:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                func_0011FFB8(slot);
                break;
            case 3:
                func_00120298(slot);
                break;
            }
        }
    }
    /* a 64-bit result keeps v0 taken for the second call, as the disc does */
    (*(s64 (**)(s32, s32))njColorBlendingModeSlot)(0, 8);
    njColorBlendingMode(1, 6);
}
