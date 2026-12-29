#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];

void BtlMod187MotionPost(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x11c);
    v8 = UnitPartPosition(*(s32 *)a0, 3);
    M(Block12, ((*(s32 *)btlUnitsPtr) + 0x104c), 128) = *(Block12 *)v8;
    v8 = UnitPartPosition(*(s32 *)a0, 50);
    M(Block12, ((*(s32 *)btlUnitsPtr) + 0xba4), 128) = *(Block12 *)v8;
    v8 = UnitPartPosition(*(s32 *)a0, 54);
    M(Block12, ((*(s32 *)btlUnitsPtr) + 0xdf8), 128) = *(Block12 *)v8;
}
