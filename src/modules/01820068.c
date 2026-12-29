#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlWorkBufferPtr[];

void func_01820068(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x24) = BattleAlloc(8);
    if (!(ArchiveRead(5, 0x133, *(s32 *)(*(s32 *)btlWorkBufferPtr)))) return;
    v8 = PackEntry(*(s32 *)(*(s32 *)btlWorkBufferPtr), 0);
    M(s32, v4, 0x4) = BtlChunkUnpackAlloc(((u8 *)&v8));
    *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&v8));
    *(s32 *)(*(s32 *)v4) = ((*(s32 *)(*(s32 *)v4)) & 0xfffffff8);
    BtlTexListLoadPack(*(s32 *)(*(s32 *)btlWorkBufferPtr), M(s32, v4, 0x4));
    ModelToggleNodeHidden(M(s32, a0, 0x8), 15);
    ModelToggleNodeHidden(M(s32, a0, 0x8), 29);
}
