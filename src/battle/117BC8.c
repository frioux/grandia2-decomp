#include "common.h"
#include "slots.h"

extern s32 BattleAlloc(s32);
extern s32 ChunkVListSize();
extern s32 ChunkPListSize();

s32 ModelVlistCopy(s32 arg0) {
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0_2 = ChunkVListSize();
    temp_v0 = BattleAlloc(temp_v0_2 * 4);
    njMemCopy4(temp_v0, arg0, temp_v0_2);
    return temp_v0;
}

s32 ModelPlistCopy(s32 arg0) {
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0_2 = ChunkPListSize();
    temp_v0 = BattleAlloc(temp_v0_2 * 2);
    njMemCopy2(temp_v0, arg0, temp_v0_2);
    return temp_v0;
}
