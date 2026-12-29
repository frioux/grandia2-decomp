#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_014903A0(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    u8 v20[0x30];
    s32 v50;
    s32 v54;
    s32 v58;
    s32 pad5C;
    u8 v60[0x580];
    switch (*(s32 *)a1) {
    case 1:
        ArchiveReadAsync(3, 5, 0);
        (*(s32 *)a1)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            (*(s32 *)a1)++;
        }
        break;
    case 3:
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        BattleFree(BtlChunkUnpackAlloc(((u8 *)&v8)));
        M(s32, a1, 0x48) = BtlChunkUnpackAlloc(((u8 *)&v8));
        *(s32 *)(M(s32, a1, 0x48)) = ((*(s32 *)(M(s32, a1, 0x48))) & 0xfffffff8);
        (*(s32 *)a1)++;
        break;
    case 4:
        vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        M(s32, a1, 0x44) = BtlChunkUnpackAlloc(((u8 *)&vC));
        M(s32, a1, 0x40) = BtlChunkUnpackAlloc(((u8 *)&vC));
        *(s32 *)(M(s32, a1, 0x40)) = ((*(s32 *)(M(s32, a1, 0x40))) & 0xfffffff8);
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, a1, 0x44));
        (*(s32 *)a1)++;
        break;
    case 5:
        v10 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 2);
        M(s32, a1, 0x4c) = BtlChunkUnpackAlloc(((u8 *)&v10));
        *(s32 *)(M(s32, a1, 0x4c)) = ((*(s32 *)(M(s32, a1, 0x4c))) & 0xfffffff8);
        (*(s32 *)a1)++;
        break;
    case 6:
        njSetTextureInfo(((u8 *)v20), PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3), 0, 0, 0);
        njSetTextureName((a1 + 80), ((u8 *)v20), 0, 0x40000000);
        M(s32, a1, 0x5c) = (a1 + 80);
        M(s32, a1, 0x60) = 1;
        njLoadTexture((a1 + 92));
        (*(s32 *)a1)++;
        break;
    case 7:
        v58 = ((u8 *)v60);
        v54 = (a1 + 100);
        v50 = 0;
        while (v50 < 32) {
            njSetTextureInfo(v58, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v50 + 4)), 0, 0, 0);
            njSetTextureName(v54, v58, 0, 0x40000000);
            v50 = (v50 + 1);
            v54 = (v54 + 12);
            v58 = (v58 + 44);
        }
        M(s32, a1, 0x1e4) = (a1 + 100);
        M(s32, a1, 0x1e8) = 32;
        njLoadTexture((a1 + 0x1e4));
        (*(s32 *)a1)++;
        break;
    case 8:
        if (BankLoadAsync(0x7d6, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 36))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            *(s32 *)a1 = 0;
        }
        break;
    }
}
