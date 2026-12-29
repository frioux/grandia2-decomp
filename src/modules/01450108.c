#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01450108(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    u8 v20[0x2f0];
    u8 v310[0x2c0];
    u8 v5D0[0x210];
    switch (*(s32 *)a0) {
    case 1:
        ArchiveReadAsync(3, 1, 0);
        (*(s32 *)a0)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            (*(s32 *)a0)++;
        }
        break;
    case 3:
        v4 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        M(s32, a0, 0x8) = BtlChunkUnpackAlloc(((u8 *)&v4));
        M(s32, a0, 0x4) = BtlChunkUnpackAlloc(((u8 *)&v4));
        *(s32 *)(M(s32, a0, 0x4)) = ((*(s32 *)(M(s32, a0, 0x4))) & 0xfffffff8);
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, a0, 0x8));
        (*(s32 *)a0)++;
        break;
    case 4:
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        M(s32, a0, 0x10) = BtlChunkUnpackAlloc(((u8 *)&v8));
        M(s32, a0, 0xc) = BtlChunkUnpackAlloc(((u8 *)&v8));
        *(s32 *)(M(s32, a0, 0xc)) = ((*(s32 *)(M(s32, a0, 0xc))) & 0xfffffff8);
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, a0, 0x10));
        (*(s32 *)a0)++;
        break;
    case 5:
        v14 = ((u8 *)v20);
        v10 = (a0 + 20);
        vC = 0;
        while (vC < 16) {
            njSetTextureInfo(v14, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (vC + 2)), 0, 0, 0);
            njSetTextureName(v10, v14, 0, 0x40000000);
            vC = (vC + 1);
            v10 = (v10 + 12);
            v14 = (v14 + 44);
        }
        njSetTextureInfo(v14, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 18), 0, 0, 0);
        njSetTextureName(v10, v14, 0, 0x40000000);
        M(s32, a0, 0xe0) = (a0 + 20);
        M(s32, a0, 0xe4) = 17;
        njLoadTexture((a0 + 224));
        (*(s32 *)a0)++;
        break;
    case 6:
        vC = ((u8 *)v310);
        v10 = (a0 + 232);
        v14 = 0;
        while (v14 < 16) {
            njSetTextureInfo(vC, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v14 + 19)), 0, 0, 0);
            njSetTextureName(v10, vC, 0, 0x40000000);
            v14 = (v14 + 1);
            v10 = (v10 + 12);
            vC = (vC + 44);
        }
        M(s32, a0, 0x1a8) = (a0 + 232);
        M(s32, a0, 0x1ac) = 16;
        njLoadTexture((a0 + 0x1a8));
        (*(s32 *)a0)++;
        break;
    case 7:
        vC = ((u8 *)v5D0);
        v10 = (a0 + 0x1b0);
        v14 = 0;
        while (v14 < 12) {
            njSetTextureInfo(vC, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v14 + 35)), 0, 0, 0);
            njSetTextureName(v10, vC, 0, 0x40000000);
            v14 = (v14 + 1);
            v10 = (v10 + 12);
            vC = (vC + 44);
        }
        M(s32, a0, 0x240) = (a0 + 0x1b0);
        M(s32, a0, 0x244) = 12;
        njLoadTexture((a0 + 0x240));
        (*(s32 *)a0)++;
        break;
    case 8:
        if (BankLoadAsync(0x19b, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 47))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            *(s32 *)a0 = 0;
        }
        break;
    }
}
