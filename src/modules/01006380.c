#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01006380(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, v4, 0x16c)) {
    case 1:
        ArchiveReadAsync(4, ((((*(s32 *)v8) - 1) * 16) + 12), 0);
        M(s32, v4, 0x16c)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
            M(s32, v4, 0x8) = BtlChunkUnpackAlloc(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5);
            M(s32, v4, 0x10) = BtlChunkUnpackAlloc(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 7);
            M(s32, v4, 0x18) = BtlChunkUnpackAlloc(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 9);
            M(s32, v4, 0x20) = BtlChunkUnpackAlloc(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 11);
            M(s32, v4, 0x28) = BtlChunkUnpackAlloc(((u8 *)&vC));
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
            M(s32, v4, 0xc) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 4);
            M(s32, v4, 0x14) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 6);
            M(s32, v4, 0x1c) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 8);
            M(s32, v4, 0x24) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 10);
            M(s32, v4, 0x2c) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 12);
            M(s32, v4, 0x16c)++;
        }
        break;
    case 3:
        v10[0] = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 13);
        M(s32, v4, 0x30) = BtlChunkUnpackAlloc(((u8 *)v10));
        M(s32, v4, 0x34) = BtlChunkUnpackAlloc(((u8 *)v10));
        *(s32 *)(M(s32, v4, 0x34)) = ((*(s32 *)(M(s32, v4, 0x34))) & 0xfffffff8);
        v10[0] = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 14);
        M(s32, v4, 0x38) = BtlChunkUnpackAlloc(((u8 *)v10));
        M(s32, v4, 0x3c) = BtlChunkUnpackAlloc(((u8 *)v10));
        *(s32 *)(M(s32, v4, 0x3c)) = ((*(s32 *)(M(s32, v4, 0x3c))) & 0xfffffff8);
        v10[0] = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 15);
        M(s32, v4, 0x40) = BtlChunkUnpackAlloc(((u8 *)v10));
        *(s32 *)(M(s32, v4, 0x40)) = ((*(s32 *)(M(s32, v4, 0x40))) & 0xfffffff8);
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x30));
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x38));
        M(s32, v4, 0x16c)++;
        break;
    case 4:
        if (BankLoadAsync(0x34a, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0x16c) = 0;
        }
        break;
    }
}
