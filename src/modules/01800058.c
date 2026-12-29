#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01800058(s32 a0, s32 a1) {
    s32 v8;
    switch (*(s32 *)a1) {
    case 1:
        ArchiveReadAsync(3, 58, 0);
        (*(s32 *)a1)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            (*(s32 *)a1)++;
        }
        break;
    case 3:
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        M(s32, a1, 0xc) = BtlChunkUnpackAlloc(((u8 *)&v8));
        M(s32, a1, 0x8) = BtlChunkUnpackAlloc(((u8 *)&v8));
        *(s32 *)(M(s32, a1, 0x8)) = ((*(s32 *)(M(s32, a1, 0x8))) & 0xfffffff8);
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, a1, 0xc));
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        *(s32 *)a1 = 0;
        break;
    }
}
