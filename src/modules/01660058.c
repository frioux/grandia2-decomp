#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01660058(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    u8 v20[0x30];
    u8 v50[0x30];
    switch (*(s32 *)a1) {
    case 1:
        ArchiveReadAsync(3, 34, 0);
        (*(s32 *)a1)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            (*(s32 *)a1)++;
        }
        break;
    case 3:
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        M(s32, a1, 0x4) = BtlChunkUnpackAlloc(((u8 *)&v8));
        *(s32 *)(M(s32, a1, 0x4)) = ((*(s32 *)(M(s32, a1, 0x4))) & 0xfffffff8);
        (*(s32 *)a1)++;
        break;
    case 4:
        vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
        M(s32, a1, 0x8) = BtlChunkUnpackAlloc(((u8 *)&vC));
        *(s32 *)(M(s32, a1, 0x8)) = ((*(s32 *)(M(s32, a1, 0x8))) & 0xfffffff8);
        (*(s32 *)a1)++;
        break;
    case 5:
        v10 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
        M(s32, a1, 0xc) = BtlChunkUnpackAlloc(((u8 *)&v10));
        *(s32 *)(M(s32, a1, 0xc)) = ((*(s32 *)(M(s32, a1, 0xc))) & 0xfffffff8);
        (*(s32 *)a1)++;
        break;
    case 6:
        njSetTextureInfo(((u8 *)v20), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4), 0, 0, 0);
        njSetTextureName((a1 + 16), ((u8 *)v20), 0, 0x40000000);
        M(s32, a1, 0x1c) = (a1 + 16);
        M(s32, a1, 0x20) = 1;
        njLoadTexture((a1 + 28));
        (*(s32 *)a1)++;
        break;
    case 7:
        njSetTextureInfo(((u8 *)v50), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5), 0, 0, 0);
        njSetTextureName((a1 + 36), ((u8 *)v50), 0, 0x40000000);
        M(s32, a1, 0x30) = (a1 + 36);
        M(s32, a1, 0x34) = 1;
        njLoadTexture((a1 + 48));
        (*(s32 *)a1)++;
        break;
    case 8:
        if (BankLoadAsync(0x7f3, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 6))) {
            (*(s32 *)a1)++;
        }
        break;
    case 9:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        *(s32 *)a1 = 0;
        break;
    }
}
