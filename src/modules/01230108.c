#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlReadBufferPtr[];

void func_01230108(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 pad1C;
    u8 v20[0x2f0];
    u8 v310[0x580];
    u8 v890[0x210];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, v4, 0x8)) {
    case 1:
        ArchiveReadAsync(5, ((((*(s32 *)v8) - (*(s32 *)v8 < 51 ? 1 : 21)) * 5) + 3), 0);
        M(s32, v4, 0x8)++;
        break;
    case 2:
        if (ArchiveReadAsync(0, 0, 0)) {
            M(s32, v4, 0x8)++;
        }
        break;
    case 3:
        vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0);
        *(s32 *)v4 = BtlChunkUnpackAlloc(((u8 *)&vC));
        M(s32, v4, 0x4) = PackEntryCopy(*(s32 *)(*(s32 *)btlReadBufferPtr), 1);
        M(s32, v4, 0x8)++;
        break;
    case 4:
        vC = PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 3);
        M(s32, v4, 0x304) = BtlChunkUnpackAlloc(((u8 *)&vC));
        M(s32, v4, 0x300) = BtlChunkUnpackAlloc(((u8 *)&vC));
        *(s32 *)(M(s32, v4, 0x300)) = ((*(s32 *)(M(s32, v4, 0x300))) & 0xfffffff8);
        BtlTexListLoadPack(*(s32 *)(*(s32 *)btlReadBufferPtr), M(s32, v4, 0x304));
        M(s32, v4, 0x8)++;
        break;
    case 5:
        v18 = ((u8 *)v20);
        v14 = (v4 + 12);
        v10 = 0;
        while (v10 < 16) {
            njSetTextureInfo(v18, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v10 + 10)), 0, 0, 0);
            njSetTextureName(v14, v18, 0, 0x40000000);
            v10 = (v10 + 1);
            v14 = (v14 + 12);
            v18 = (v18 + 44);
        }
        njSetTextureInfo(v18, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 4), 0, 0, 0);
        njSetTextureName(v14, v18, 0, 0x40000000);
        M(s32, v4, 0xd8) = (v4 + 12);
        M(s32, v4, 0xdc) = 17;
        njLoadTexture((v4 + 216));
        M(s32, v4, 0x8)++;
        break;
    case 6:
        v10 = ((u8 *)v310);
        v14 = (v4 + 224);
        v18 = 0;
        while (v18 < 32) {
            njSetTextureInfo(v10, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v18 + 38)), 0, 0, 0);
            njSetTextureName(v14, v10, 0, 0x40000000);
            v18 = (v18 + 1);
            v14 = (v14 + 12);
            v10 = (v10 + 44);
        }
        M(s32, v4, 0x260) = (v4 + 224);
        M(s32, v4, 0x264) = 32;
        njLoadTexture((v4 + 0x260));
        M(s32, v4, 0x8)++;
        break;
    case 7:
        v10 = ((u8 *)v890);
        v14 = (v4 + 0x268);
        v18 = 0;
        while (v18 < 12) {
            njSetTextureInfo(v10, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), (v18 + 26)), 0, 0, 0);
            njSetTextureName(v14, v10, 0, 0x40000000);
            v18 = (v18 + 1);
            v14 = (v14 + 12);
            v10 = (v10 + 44);
        }
        M(s32, v4, 0x2f8) = (v4 + 0x268);
        M(s32, v4, 0x2fc) = 12;
        njLoadTexture((v4 + 0x2f8));
        M(s32, v4, 0x8)++;
        break;
    case 8:
        if (BankLoadAsync(0x7d1, PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 5))) {
            M(s32, v4, 0x8)++;
        }
        break;
    case 9:
        BattleFree(*(s32 *)(*(s32 *)btlReadBufferPtr));
        M(s32, v4, 0x8) = 0;
        break;
    }
}
