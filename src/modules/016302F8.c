#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_016302F8(s32 a0, s32 a1) {
    s32 v8;
    switch (M(s32, a1, 0x10)) {
    case 1:
        ArchiveReadAsync(3, 31, 0);
        M(s32, a1, 0x10)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            M(s32, a1, 0x10)++;
        }
        break;
    case 3:
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        *(s32 *)a1 = BtlChunkUnpackAlloc(((u8 *)&v8));
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        M(s32, a1, 0x4) = BtlChunkUnpackAlloc(((u8 *)&v8));
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
        M(s32, a1, 0x8) = BtlChunkUnpackAlloc(((u8 *)&v8));
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
        M(s32, a1, 0xc) = BtlChunkUnpackAlloc(((u8 *)&v8));
        M(s32, a1, 0x10)++;
        break;
    case 4:
        if (BankLoadAsync(0x7f0, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4))) {
            M(s32, a1, 0x10)++;
        }
        break;
    case 5:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        M(s32, a1, 0x10) = 0;
        break;
    }
}
