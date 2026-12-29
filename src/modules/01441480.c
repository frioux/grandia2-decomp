#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01441480(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    u8 v20[0x2f0];
    u8 v310[0x580];
    u8 v890[0x210];
    switch (*(s32 *)a1) {
    case 1:
        ArchiveReadAsync(3, 0, 0);
        (*(s32 *)a1)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            (*(s32 *)a1)++;
        }
        break;
    case 3:
        v8 = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        M(s32, a1, 0x2fc) = BtlChunkUnpackAlloc(((u8 *)&v8));
        M(s32, a1, 0x2f8) = BtlChunkUnpackAlloc(((u8 *)&v8));
        *(s32 *)(M(s32, a1, 0x2f8)) = ((*(s32 *)(M(s32, a1, 0x2f8))) & 0xfffffff8);
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, a1, 0x2fc));
        (*(s32 *)a1)++;
        break;
    case 4:
        v14 = ((u8 *)v20);
        v10 = (a1 + 4);
        vC = 0;
        while (vC < 16) {
            njSetTextureInfo(v14, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (vC + 2)), 0, 0, 0);
            njSetTextureName(v10, v14, 0, 0x40000000);
            vC = (vC + 1);
            v10 = (v10 + 12);
            v14 = (v14 + 44);
        }
        njSetTextureInfo(v14, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 1), 0, 0, 0);
        njSetTextureName(v10, v14, 0, 0x40000000);
        M(s32, a1, 0xd0) = (a1 + 4);
        M(s32, a1, 0xd4) = 17;
        njLoadTexture((a1 + 208));
        (*(s32 *)a1)++;
        break;
    case 5:
        vC = ((u8 *)v310);
        v10 = (a1 + 216);
        v14 = 0;
        while (v14 < 32) {
            njSetTextureInfo(vC, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v14 + 30)), 0, 0, 0);
            njSetTextureName(v10, vC, 0, 0x40000000);
            v14 = (v14 + 1);
            v10 = (v10 + 12);
            vC = (vC + 44);
        }
        M(s32, a1, 0x258) = (a1 + 216);
        M(s32, a1, 0x25c) = 32;
        njLoadTexture((a1 + 0x258));
        (*(s32 *)a1)++;
        break;
    case 6:
        vC = ((u8 *)v890);
        v10 = (a1 + 0x260);
        v14 = 0;
        while (v14 < 12) {
            njSetTextureInfo(vC, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v14 + 18)), 0, 0, 0);
            njSetTextureName(v10, vC, 0, 0x40000000);
            v14 = (v14 + 1);
            v10 = (v10 + 12);
            vC = (vC + 44);
        }
        M(s32, a1, 0x2f0) = (a1 + 0x260);
        M(s32, a1, 0x2f4) = 12;
        njLoadTexture((a1 + 0x2f0));
        (*(s32 *)a1)++;
        break;
    case 7:
        if (BankLoadAsync(0x7d1, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 62))) {
            BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
            *(s32 *)a1 = 0;
        }
    }
}
