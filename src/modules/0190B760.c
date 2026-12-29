#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_0190B760(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    switch (M(s32, v4, 0x52c)) {
    case 1:
        ArchiveReadAsync(6, (*(s32 *)(M(s32, a0, 0x11c)) == 5 ? 53 : 55), 0);
        M(s32, v4, 0x52c)++;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
            M(s32, v4, 0x8) = BtlChunkUnpackAlloc(((u8 *)&v8));
            M(s32, v4, 0xc) = BtlChunkUnpackAlloc(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0xc)) = ((*(s32 *)(M(s32, v4, 0xc))) & 0xfffffff8);
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x8));
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0x52c) = 0;
        }
        break;
    }
}
