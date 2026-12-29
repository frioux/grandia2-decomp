#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_014C0198(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10[4];
    u8 v20[0x30];
    switch (*(s32 *)a1) {
    case 1:
        ArchiveReadAsync(3, 8, 0);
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
        (*(s32 *)a1)++;
        break;
    case 4:
        vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        M(s32, a1, 0x14) = BtlChunkUnpackAlloc(((u8 *)&vC));
        M(s32, a1, 0x10) = BtlChunkUnpackAlloc(((u8 *)&vC));
        *(s32 *)(M(s32, a1, 0x10)) = ((*(s32 *)(M(s32, a1, 0x10))) & 0xfffffff8);
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, a1, 0x14));
        (*(s32 *)a1)++;
        break;
    case 5:
        v10[0] = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
        M(s32, a1, 0x18) = BtlChunkUnpackAlloc(((u8 *)v10));
        *(s32 *)(M(s32, a1, 0x18)) = ((*(s32 *)(M(s32, a1, 0x18))) & 0xfffffff8);
        (*(s32 *)a1)++;
        break;
    case 6:
        njSetTextureInfo(((u8 *)v20), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3), 0, 0, 0);
        njSetTextureName((a1 + 28), ((u8 *)v20), 0, 0x40000000);
        M(s32, a1, 0x28) = (a1 + 28);
        M(s32, a1, 0x2c) = 1;
        njLoadTexture((a1 + 40));
        (*(s32 *)a1)++;
        break;
    case 7:
        if (BankLoadAsync(0x7d9, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4))) {
            (*(s32 *)a1)++;
        }
        break;
    case 8:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        *(s32 *)a1 = 0;
        break;
    }
}
