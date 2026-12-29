#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];

void BtlMod193MotionPost(s32 a0) {
    s32 v4;
    v4 = M(s32, a0, 0x11c);
    M(Block12, ((*(s32 *)btlUnitsPtr) + 0xba4), 128) = *(Block12 *)(UnitPartPosition(*(s32 *)a0, 55));
    M(Block12, ((*(s32 *)btlUnitsPtr) + 0xdf8), 128) = *(Block12 *)(UnitPartPosition(*(s32 *)a0, 39));
}
