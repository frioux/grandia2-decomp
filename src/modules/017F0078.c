#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_017F0078(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    switch (M(s32, a0, 0x1c)) {
    case 1:
        ArchiveReadAsync(3, 43, 0);
        M(s32, a0, 0x1c)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            M(s32, a0, 0x1c)++;
        }
        break;
    case 3:
        v4 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        M(s32, a0, 0x14) = BtlChunkUnpackAlloc(((u8 *)&v4));
        M(s32, a0, 0x8) = BtlChunkUnpackAlloc(((u8 *)&v4));
        *(s32 *)(M(s32, a0, 0x8)) = ((*(s32 *)(M(s32, a0, 0x8))) & 0xfffffff8);
        M(s32, M(s32, a0, 0x8), 0x18) = 0x4000;
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, a0, 0x14));
        M(s32, a0, 0x1c)++;
        break;
    case 4:
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        BattleFree(BtlChunkUnpackAlloc(((u8 *)&v8)));
        M(s32, a0, 0xc) = BtlChunkUnpackAlloc(((u8 *)&v8));
        *(s32 *)(M(s32, a0, 0xc)) = ((*(s32 *)(M(s32, a0, 0xc))) & 0xfffffff8);
        M(s32, a0, 0x1c)++;
        break;
    case 5:
        vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
        M(s32, a0, 0x18) = BtlChunkUnpackAlloc(((u8 *)&vC));
        M(s32, a0, 0x10) = BtlChunkUnpackAlloc(((u8 *)&vC));
        *(s32 *)(M(s32, a0, 0x10)) = ((*(s32 *)(M(s32, a0, 0x10))) & 0xfffffff8);
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, a0, 0x18));
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        M(s32, a0, 0x1c) = 0;
        break;
    }
}
