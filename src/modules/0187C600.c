#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];

void BtlMod187Unit7Attack0Reaction4(s32 a0) {
    s32 v4;
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            v4 = M(s32, a0, 0x120);
            M(s32, a0, 0x28) = M(s32, v4, 0x58);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x90);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            M(f32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x38) = (M(f32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x38) + 0.5f);
            M(Block12, a0, 128) = *(Block12 *)(UnitPartPosition(4, 55));
            M(f32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x38) = (M(f32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x38) - 0.5f);
            if (BtlMotionEventFind(a0, 2, 0)) {
                M(s32, a0, 0x3c) = 0;
            }
        }
        break;
    }
}
