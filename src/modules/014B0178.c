#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_014B0178(s32 a0, s32 a1) {
    s32 v8;
    s32 padC;
    u8 v10[0x30];
    switch (*(s32 *)a1) {
    case 1:
        ArchiveReadAsync(3, 7, 0);
        (*(s32 *)a1)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            (*(s32 *)a1)++;
        }
        break;
    case 3:
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        M(s32, a1, 0x8) = BtlChunkUnpackAlloc(((u8 *)&v8));
        M(s32, a1, 0x4) = BtlChunkUnpackAlloc(((u8 *)&v8));
        *(s32 *)(M(s32, a1, 0x4)) = ((*(s32 *)(M(s32, a1, 0x4))) & 0xfffffff8);
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, a1, 0x8));
        (*(s32 *)a1)++;
        break;
    case 4:
        njSetTextureInfo(((u8 *)v10), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1), 0, 0, 0);
        njSetTextureName((a1 + 20), ((u8 *)v10), 0, 0x40000000);
        M(s32, a1, 0x20) = (a1 + 20);
        M(s32, a1, 0x24) = 1;
        njLoadTexture((a1 + 32));
        (*(s32 *)a1)++;
        break;
    case 5:
        if (BankLoadAsync(0x7d8, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2))) {
            (*(s32 *)a1)++;
        }
        break;
    case 6:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        *(s32 *)a1 = 0;
        break;
    }
}
