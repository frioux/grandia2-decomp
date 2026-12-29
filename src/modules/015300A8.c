#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_015300A8(s32 a0, s32 a1) {
    s32 v8;
    s32 padC;
    u8 v10[0x30];
    u8 v40[0x30];
    switch (M(s32, a1, 0x38)) {
    case 1:
        ArchiveReadAsync(3, 15, 0);
        M(s32, a1, 0x38)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            M(s32, a1, 0x38)++;
        }
        break;
    case 3:
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 6);
        M(s32, a1, 0x4) = BtlChunkUnpackAlloc(((u8 *)&v8));
        *(s32 *)a1 = BtlChunkUnpackAlloc(((u8 *)&v8));
        *(s32 *)(*(s32 *)a1) = ((*(s32 *)(*(s32 *)a1)) & 0xfffffff8);
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, a1, 0x4));
        M(s32, a1, 0x38)++;
        break;
    case 4:
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 7);
        M(s32, a1, 0x8) = BtlChunkUnpackAlloc(((u8 *)&v8));
        *(s32 *)(M(s32, a1, 0x8)) = ((*(s32 *)(M(s32, a1, 0x8))) & 0xfffffff8);
        M(s32, a1, 0x38)++;
        break;
    case 5:
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 8);
        M(s32, a1, 0xc) = BtlChunkUnpackAlloc(((u8 *)&v8));
        *(s32 *)(M(s32, a1, 0xc)) = ((*(s32 *)(M(s32, a1, 0xc))) & 0xfffffff8);
        M(s32, a1, 0x38)++;
        break;
    case 6:
        njSetTextureInfo(((u8 *)v10), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 10), 0, 0, 0);
        njSetTextureName((a1 + 16), ((u8 *)v10), 0, 0x40000000);
        M(s32, a1, 0x1c) = (a1 + 16);
        M(s32, a1, 0x20) = 1;
        njLoadTexture((a1 + 28));
        M(s32, a1, 0x38)++;
        break;
    case 7:
        njSetTextureInfo(((u8 *)v40), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 9), 0, 0, 0);
        njSetTextureName((a1 + 36), ((u8 *)v40), 0, 0x40000000);
        M(s32, a1, 0x30) = (a1 + 36);
        M(s32, a1, 0x34) = 1;
        njLoadTexture((a1 + 48));
        M(s32, a1, 0x38)++;
        break;
    case 8:
        if (BankLoadAsync(0x7e0, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5))) {
            M(s32, a1, 0x38)++;
        }
        break;
    case 9:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        M(s32, a1, 0x38) = 0;
        break;
    }
}
