#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_019F8018(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    switch (M(s32, v4, 0x64)) {
    case 1:
        ArchiveReadAsync(6, 151, 0);
        M(s32, v4, 0x64)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
            M(s32, v4, 0x8) = BtlChunkUnpackAlloc(((u8 *)&v8));
            M(s32, v4, 0xc) = BtlChunkUnpackAlloc(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0xc)) = ((*(s32 *)(M(s32, v4, 0xc))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4);
            M(s32, v4, 0x10) = BtlChunkUnpackAlloc(((u8 *)&v8));
            M(s32, v4, 0x14) = BtlChunkUnpackAlloc(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0x14)) = ((*(s32 *)(M(s32, v4, 0x14))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5);
            M(s32, v4, 0x18) = BtlChunkUnpackAlloc(((u8 *)&v8));
            M(s32, v4, 0x1c) = BtlChunkUnpackAlloc(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0x1c)) = ((*(s32 *)(M(s32, v4, 0x1c))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 7);
            M(s32, v4, 0x20) = BtlChunkUnpackAlloc(((u8 *)&v8));
            M(s32, v4, 0x24) = BtlChunkUnpackAlloc(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0x24)) = ((*(s32 *)(M(s32, v4, 0x24))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 8);
            M(s32, v4, 0x28) = BtlChunkUnpackAlloc(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 9);
            M(s32, v4, 0x2c) = BtlChunkUnpackAlloc(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0x2c)) = ((*(s32 *)(M(s32, v4, 0x2c))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 10);
            M(s32, v4, 0x30) = BtlChunkUnpackAlloc(((u8 *)&v8));
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 11);
            M(s32, v4, 0x34) = BtlChunkUnpackAlloc(((u8 *)&v8));
            *(s32 *)(M(s32, v4, 0x34)) = ((*(s32 *)(M(s32, v4, 0x34))) & 0xfffffff8);
            v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 12);
            M(s32, v4, 0x38) = BtlChunkUnpackAlloc(((u8 *)&v8));
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            M(s32, v4, 0x64)++;
        }
        break;
    case 3:
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x8));
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x10));
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x18));
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x20));
        M(s32, v4, 0x64)++;
        break;
    case 4:
        if (BankLoadAsync(0xb12, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0x64) = 0;
        }
        break;
    }
}
