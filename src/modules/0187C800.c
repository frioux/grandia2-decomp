#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];

void BtlMod187CameraShot4(s32 a0, s32 a1) {
    s32 v8;
    switch (M(s32, a1, 0x8)) {
    case 0:
        *(s32 *)a1 = ((*(s32 *)a1) | 0x2000);
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    case 1:
        v8 = ((*(s32 *)btlUnitsPtr) + 0x9d0);
        M(Block12, a0, 52) = *(Block12 *)(UnitPartPosition(M(s32, M(s32, a1, 0xc), 0x58), 1));
        M(f32, a0, 0x38) = (M(f32, a0, 0x38) - 2e+02f);
        M(f32, a0, 0x40) = (*(f32 *)v8 + (njSin(((M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0xa8)) + 0x1000)) * 2048.0f));
        M(f32, a0, 0x44) = 2e+02f;
        M(f32, a0, 0x48) = (M(f32, v8, 0x8) + (njCos(((M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0xa8)) + 0x1000)) * 2048.0f));
        break;
    }
}
