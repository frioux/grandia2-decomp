#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01250BA8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, v4, 0x10)) {
    case 1:
        ArchiveReadAsync(5, ((((*(s32 *)v8) - (*(s32 *)v8 < 51 ? 1 : 21)) * 5) + 3), 0);
        M(s32, v4, 0x10)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
            *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&vC));
            M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
            M(s32, v4, 0x10)++;
        }
        break;
    case 3:
        if (BankLoadAsync(0x7d5, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3))) {
            M(s32, v4, 0x10)++;
        }
        break;
    case 4:
        v10[0] = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4);
        M(s32, v4, 0xc) = BtlChunkUnpackAlloc(((u8 *)v10));
        M(s32, v4, 0x8) = BtlChunkUnpackAlloc(((u8 *)v10));
        *(s32 *)(M(s32, v4, 0x8)) = ((*(s32 *)(M(s32, v4, 0x8))) & 0xfffffff8);
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0xc));
        M(s32, v4, 0x10)++;
        break;
    case 5:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        M(s32, v4, 0x10) = 0;
        break;
    }
}
