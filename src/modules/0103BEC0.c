#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_0103BEC0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, v4, 0x2c)) {
    case 1:
        ArchiveReadAsync(4, ((((*(s32 *)v8) - 1) * 16) + 13), 0);
        M(s32, v4, 0x2c)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            M(s32, v4, 0x8) = BtlChunkUnpackAlloc(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
            M(s32, v4, 0xc) = BtlChunkUnpackAlloc(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
            M(s32, v4, 0x10) = BtlChunkUnpackAlloc(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4);
            M(s32, v4, 0x14) = BtlChunkUnpackAlloc(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5);
            M(s32, v4, 0x18) = BtlChunkUnpackAlloc(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 6);
            M(s32, v4, 0x1c) = BtlChunkUnpackAlloc(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 7);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&vC));
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 9);
            M(s32, v4, 0x20) = BtlChunkUnpackAlloc(((u8 *)&vC));
            *(s32 *)(M(s32, v4, 0x20)) = ((*(s32 *)(M(s32, v4, 0x20))) & 0xfffffff8);
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 10);
            M(s32, v4, 0x24) = BtlChunkUnpackAlloc(((u8 *)&vC));
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 8);
            M(s32, v4, 0x2c)++;
        }
        break;
    case 3:
        if (BankLoadAsync(0x353, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            M(s32, v4, 0x2c) = 0;
        }
        break;
    }
}
