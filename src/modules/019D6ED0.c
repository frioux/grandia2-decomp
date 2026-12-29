#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_019D6ED0(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    switch (M(s32, v4, 0x44)) {
    case 1:
        ArchiveReadAsync(6, 129, 0);
        M(s32, v4, 0x44)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
            M(s32, v4, 0x8) = BtlChunkUnpackAlloc(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
            M(s32, v4, 0xc) = BtlChunkUnpackAlloc(((u8 *)&v8));
            M(s32, v4, 0x10) = BtlChunkUnpackAlloc(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0x10)) = ((*(s32 *)(M(s32, v4, 0x10))) & 0xfffffff8);
            *(s32 *)(M(s32, M(s32, v4, 0x10), 0x2c)) = ((*(s32 *)(M(s32, M(s32, v4, 0x10), 0x2c))) & 0xfffffff8);
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0xc));
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0x44) = 0;
        }
        break;
    }
}
